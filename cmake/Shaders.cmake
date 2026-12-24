include_guard(GLOBAL)

find_package(Vulkan REQUIRED)


set(GLSLC_VULKAN_VERSION "1.4" CACHE STRING "Vulkan version")

if(NOT TARGET Vulkan::glslc)
	find_program(GLSLC_EXECUTABLE glslc REQUIRED)
	add_executable(Vulkan::glslc IMPORTED)
	set_property(TARGET Vulkan::glslc PROPERTY IMPORTED_LOCATION "${GLSLC_EXECUTABLE}")
endif()

function(add_shaders TARGET_NAME)
	set(SHADER_BUILD_DIR "${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}")
	set(DEP_DIR "${CMAKE_CURRENT_BINARY_DIR}/${TARGET_NAME}_deps")
	set(SPIRV_OUTPUTS "")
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
	endforeach()

	add_custom_target(${TARGET_NAME} ALL DEPENDS ${SPIRV_OUTPUTS})

	set_target_properties(${TARGET_NAME} PROPERTIES SHADER_SPV_FILES "${SPIRV_OUTPUTS}")
endfunction(add_shaders)
