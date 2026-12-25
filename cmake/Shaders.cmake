include_guard(GLOBAL)

find_package(Vulkan REQUIRED)


set(GLSLC_VULKAN_VERSION "1.3" CACHE STRING "Vulkan version")

if(NOT TARGET Vulkan::glslc)
	find_program(GLSLC_EXECUTABLE glslc REQUIRED)
	add_executable(Vulkan::glslc IMPORTED)
	set_property(TARGET Vulkan::glslc PROPERTY IMPORTED_LOCATION "${GLSLC_EXECUTABLE}")
endif()

set(GEN_SHADER_C_SCRIPT "${CMAKE_BINARY_DIR}/cmake_gen_shader_c.cmake")
file(WRITE "${GEN_SHADER_C_SCRIPT}" [=[
file(WRITE "${OUT_C}" "#include \"${TARGET_NAME}.h\"\n\n")
string(REPLACE "|" ";" SPV_LIST "${SPV_FILES}")
string(REPLACE "|" ";" VAR_LIST "${VAR_NAMES}")
list(LENGTH SPV_LIST COUNT)
math(EXPR LAST_IDX "${COUNT} - 1")

foreach(I RANGE ${LAST_IDX})
	list(GET SPV_LIST ${I} SPV_PATH)
	list(GET VAR_LIST ${I} VAR_NAME)

	file(READ "${SPV_PATH}" HEX_DATA HEX)
	string(REGEX REPLACE "([0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f][0-9a-f])" "\\1\n    " LINES "${HEX_DATA}")
	string(REGEX REPLACE "([0-9a-f][0-9a-f])" "0x\\1, " BYTES "${LINES}")
	string(REPLACE ", \n" ",\n" BYTES "${BYTES}")
	file(APPEND "${OUT_C}"
		"_Alignas(uint32_t) static const char ${VAR_NAME}_data[] = {\n    ${BYTES}\n};\n"
		"const char* const ${VAR_NAME} = ${VAR_NAME}_data;\n"
		"const size_t ${VAR_NAME}_size = sizeof(${VAR_NAME}_data);\n\n"
	)
endforeach()
]=])

function(add_shaders TARGET_NAME)
	set(SHADER_BUILD_DIR "${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}")
	set(DEP_DIR "${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}_deps")
	set(HEADER_FILE "${SHADER_BUILD_DIR}/${TARGET_NAME}.h")
	set(SOURCE_FILE "${SHADER_BUILD_DIR}/${TARGET_NAME}.c")

	set(H_CONTENT "#pragma once\n#include <stddef.h>\n#include <stdint.h>\n\n")

	set(SPIRV_OUTPUTS "")
	set(VAR_NAMES "")
	foreach(SHADER_SRC IN LISTS ARGN)
		get_filename_component(SHADER_ABS "${SHADER_SRC}" ABSOLUTE)
		get_filename_component(SHADER_NAME "${SHADER_ABS}" NAME)
			
		set(STAGE_FLAG "")
		if(SHADER_NAME MATCHES "\\.vertex\\.glsl$")
			set(STAGE_FLAG "-fshader-stage=vertex")
		elseif(SHADER_NAME MATCHES "\\.fragment\\.glsl$")
			set(STAGE_FLAG "-fshader-stage=fragment")
		elseif(SHADER_NAME MATCHES "\\.compute\\.glsl$")
			set(STAGE_FLAG "-fshader-stage=compute")
		endif()

		set(SPIRV_FILE "${SHADER_BUILD_DIR}/${SHADER_NAME}.spv")
		set(DEP_FILE "${DEP_DIR}/${SHADER_NAME}.d")

		add_custom_command(
			OUTPUT "${SPIRV_FILE}"
			COMMAND ${CMAKE_COMMAND} -E make_directory "${SHADER_BUILD_DIR}"
			COMMAND ${CMAKE_COMMAND} -E make_directory "${DEP_DIR}"
			COMMAND Vulkan::glslc ${STAGE_FLAG} --target-env=vulkan${GLSLC_VULKAN_VERSION} -MD -MF "${DEP_FILE}" "${SHADER_ABS}" -o "${SPIRV_FILE}"
			DEPENDS "${SHADER_ABS}"
			DEPFILE "${DEP_FILE}"
			COMMENT "Compiling shader: ${SHADER_NAME}"
			VERBATIM
		)
		list(APPEND SPIRV_OUTPUTS "${SPIRV_FILE}")
		string(REGEX REPLACE "\\.(glsl|spv)$" "" CLEAN_NAME "${SHADER_NAME}")
		
		string(REGEX REPLACE "[^a-zA-Z0-9_]" "_" VAR_NAME "${CLEAN_NAME}")

		list(APPEND VAR_NAMES "${VAR_NAME}")
		string(APPEND H_CONTENT
			"extern const char* const ${VAR_NAME};\n"
			"extern const size_t ${VAR_NAME}_size;\n\n"
		)
	endforeach()

	file(GENERATE OUTPUT "${HEADER_FILE}" CONTENT "${H_CONTENT}")

	string(REPLACE ";" "|" SPV_STR "${SPIRV_OUTPUTS}")
	string(REPLACE ";" "|" VAR_STR "${VAR_NAMES}")

	add_custom_command(
		OUTPUT "${SOURCE_FILE}"
		COMMAND ${CMAKE_COMMAND}
				-DSPV_FILES=${SPV_STR}
				-DVAR_NAMES=${VAR_STR}
				-DTARGET_NAME=${TARGET_NAME}
				-DOUT_C=${SOURCE_FILE}
				-P "${GEN_SHADER_C_SCRIPT}"
		DEPENDS ${SPIRV_OUTPUTS} "${GEN_SHADER_C_SCRIPT}"
		COMMENT "Embedding SPIR-V into ${TARGET_NAME}.c"
		VERBATIM
	)

	add_library(${TARGET_NAME} STATIC "${SOURCE_FILE}")
	set_target_properties(${TARGET_NAME} PROPERTIES
		C_STANDARD 11
		C_STANDARD_REQUIRED ON
		SHADER_SPV_FILES "${SPIRV_OUTPUTS}"
	)

	target_include_directories(${TARGET_NAME} PUBLIC "${SHADER_BUILD_DIR}")
endfunction(add_shaders)
