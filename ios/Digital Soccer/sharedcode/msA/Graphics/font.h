#pragma once

#include "../Util/definitions.h"
#include "program.h"

#ifdef IS_IOS
#include <OpenGLES/ES2/gl.h>
#include <OpenGLES/ES2/glext.h>
#endif
#ifdef IS_ANDROID
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
#endif

#ifdef IS_PC
#define GL_GLEXT_PROTOTYPES 1
#include <windows.h>

#include <gl/glew.h>
#include <gl/gl.h>
#include <gl/GLU.h>


#endif
//FreeType Headers
#include "ft2build.h"
#include FT_FREETYPE_H

//Some STL headers
#include <vector>
#include <string>


struct font_t {
	unsigned int font_texture;
	float pt;
	float advance[128];
	float width[128];
	float height[128];
	float tex_x1[128];
	float tex_x2[128];
	float tex_y1[128];
	float tex_y2[128];
	float offset_x[128];
	float offset_y[128];
	int initialized;
};

typedef struct font_t font_t;

class font
{
public:

	font();

	void load(const char* fontPath, int size);

	void render(std::string msg, float x, float y, float red, float green, float blue, float alpha, bool enabledOnPause = false);

	void render(std::vector<std::string> Texts, std::vector<float> lineOffsets, float x, float y, float red, float green, float blue, float alpha, bool enabledOnPause = false);

	void getTextSize(std::string msg, float* width, float* height); 

protected:

	font_t* load_font(const char* path, int point_size, int dpi);

	GLfloat* mVertices;

	GLuint mProgram;  

	program* mProgramObject;

	GLint uColor;
	GLint uReserved1;
	
	font_t* mFont;

	int mFontSize;

};


