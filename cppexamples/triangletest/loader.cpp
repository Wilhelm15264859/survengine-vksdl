#include <stddef.h>

#include "cglm/struct.h"

#include "surv/core.h"
#include "surv/common.h"

#include "surv/file.h"
// #include "surv/render/texture.h"
#include "surv/render/render.h"
#include "surv/render/buffer.h"
#include "surv/render/window.h"
#include "surv/render/material.h"
#include "surv/render/texture.h"
#include "tritest_shaders.h"

typedef struct {
	SurvVertexBuffer* triangleubo;
	SurvVertexBuffer* trianglevbo;
	SurvMaterial* trianglemat;
	SurvTexture* triangletex;
	u32 vertexcount;
	
	float angle;
	float time_acc;
	vec3s pos;
	vec3s campos;
} TriangleSceneData;

struct TriangleUBO {
	alignas(16) mat4s model;
	alignas(16) mat4s view;
	alignas(16) mat4s projection;
};

typedef struct {
    vec3s pos;
    vec3s color;
    vec2s uv;
} Vertex;

static TriangleSceneData state = {
	.trianglevbo = NULL,
	.vertexcount = 3,
};

static void setupParams (TriangleSceneData* data) {
	data->angle = 0.0f;
	data->time_acc = 0.0f;
	data->pos = (vec3s){{ 0.0f, 0.0f, 0.0f }};
	data->campos = (vec3s){{ 0.0f, 0.0f, 3.0f }};

}

static File TRIANGLE_VERTEX;
static File TRIANGLE_FRAGMENT;

static void onInit ( Payload* payload ) {
	FILE* log = fopen("log", "wt");
	TriangleSceneData* data = (TriangleSceneData*)payload->ptr;
	TRIANGLE_VERTEX = (File) {	 triangle_vertex,	triangle_vertex_size };
	TRIANGLE_FRAGMENT = (File) { triangle_fragment,	triangle_fragment_size };

	setupParams(data);
	
	survSpawnTexture(payload->rootwin, "testpic.png", &data->triangletex);
	
	SurvVertexAttribute attrs[] = {
		{0, 0, SurvVertexAttribute::SURV_VERTEX_VEC3, offsetof(Vertex, pos)},
		{1, 0, SurvVertexAttribute::SURV_VERTEX_VEC3, offsetof(Vertex, color)},
		{2, 0, SurvVertexAttribute::SURV_VERTEX_VEC2, offsetof(Vertex, uv)},
	};
	SurvVertexBinding bind = {
		.binding = 0,
		.stride = sizeof(Vertex),
		.rate = SurvVertexBinding::SURV_INPUT_RATE_VERTEX
	};
	survSetVertexAttributes(attrs, 3);
	survSetVertexBindings(&bind, 1);
	data->trianglemat = survCreateMaterial();
	survSetupMaterialBinding ( payload->rootwin, data->trianglemat, 2,
		(SurvMaterialBinding) { 0, SurvMaterialBinding::SURV_DESCRIPTOR_UNIFORM_BUFFER, SURV_SHADER_STAGE_VERTEX_BIT },
		(SurvMaterialBinding) { 1, SurvMaterialBinding::SURV_DESCRIPTOR_SAMPLER, SURV_SHADER_STAGE_FRAGMENT_BIT }
	);
	survSetupMaterialShader ( payload->rootwin, data->trianglemat, 2,
		(Shader) { SURV_SHADER_STAGE_VERTEX_BIT,	"main",	TRIANGLE_VERTEX		},
		(Shader) { SURV_SHADER_STAGE_FRAGMENT_BIT,	"main",	TRIANGLE_FRAGMENT	}
	);
	
	static const Vertex vertices[] = {
		{ { -0.5f, -0.5f, 0.0f }, { 1.0f, 0.0f, 0.0f }, {0.0f, 0.0f} },
		{ {  0.5f, -0.5f, 0.0f }, { 0.0f, 1.0f, 0.0f }, {1.0f, 0.0f} },
		{ {  0.0f,  0.5f, 0.0f }, { 0.0f, 0.0f, 1.0f }, {0.5f, 1.0f} },
	};

	data->vertexcount = sizeof(vertices) / sizeof(Vertex);

	survBufferCreate(&data->triangleubo, sizeof(struct TriangleUBO), (SurvBufferUsage)(SURV_BUFFER_USAGE_UNIFORM | SURV_BUFFER_USAGE_WRITE));
	survBufferCreate(&data->trianglevbo, sizeof(vertices), (SurvBufferUsage)(SURV_BUFFER_USAGE_VERTEX | SURV_BUFFER_USAGE_WRITE));
	survBufferWrite(data->trianglevbo, vertices, 0, sizeof(vertices));

	int res = survMaterialSetUniform(data->trianglemat, 0, data->triangleubo, 0, sizeof(struct TriangleUBO));
	fprintf(log, "survMaterialSetUniform: %d\n", res);
	res = survMaterialSetTexture(data->trianglemat, 1, data->triangletex);
	fprintf(log, "survMaterialSetTexture: %d\n", res);
	fflush(log);
	fclose(log);
}

static void onUpdate ( Payload* payload ) {
	TriangleSceneData* data = (TriangleSceneData*)payload->ptr;

	float dt = (float) payload->delta;
	data->time_acc += dt;
	data->angle += glm_rad ( 90.0f ) * dt;
	data->pos.x = sinf ( data->time_acc * 2.0f ) * 1.2f;
}

static void onRender ( Payload* payload ) {
	TriangleSceneData* data = (TriangleSceneData*)payload->ptr;

	mat4s model = glms_mat4_identity ( );
	model = glms_translate ( model, data->pos );
	model = glms_rotate_y ( model, data->angle );

	mat4s view = glms_lookat (
		data->campos,
		(vec3s){{ 0.0f, 0.0f, 0.0f }},
		(vec3s){{ 0.0f, 1.0f, 0.0f }}
	);
	mat4s proj = glms_perspective ( glm_rad ( 60.0f ), (float)DEFAULT_WIDTH / (float)DEFAULT_HEIGHT, 0.1f, 100.0f );
	struct TriangleUBO ubo = {
		.model = model,
		.view = view,
		.projection = proj
	};
	// survTextureBind ( payload->rootwin, data->texture, 0 );
	// survSpSetInt  ( payload->rootwin, data->program, "u_Texture", 0 );
	// survSpSetMat4 ( payload->rootwin, data->program, "u_Model",      (const float*)model.raw );
	// survSpSetMat4 ( payload->rootwin, data->program, "u_View",       (const float*)view.raw );
	// survSpSetMat4 ( payload->rootwin, data->program, "u_Projection", (const float*)proj.raw );
	survBufferWrite(data->triangleubo, &ubo, 0, sizeof(ubo));
	// survRenderObjectDraw ( payload->rootwin, data->triangle, data->program );
	survSetCurrentMaterial(payload->rootwin, data->trianglemat);
	survDrawVertices(payload->rootwin, data->trianglevbo, data->vertexcount);
}

static void onTerminate ( Payload* payload ) {
	TriangleSceneData* data = (TriangleSceneData*)payload->ptr;
	
	survBufferDestroy(&data->trianglevbo);
	survBufferDestroy(&data->triangleubo);
	survDestroyMaterial(data->trianglemat);
	survDestroyTexture(&data->triangletex);
	data->trianglemat = NULL;
}

static const Scene game = {
	.payload = &state,
	.init = onInit,
	.terminate = onTerminate,
	.update = onUpdate,
	.render = onRender
};


extern "C" int preinit ( void ) {
	// survSetTitle ( "Triangle test - Surv Engine" );
	survLoadScene ( &game );
	return OK;
}

extern "C" void postterminate ( void ) { /* PLACEHOLDER */ }