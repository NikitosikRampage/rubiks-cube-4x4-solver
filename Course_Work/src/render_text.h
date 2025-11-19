#ifndef RENDER_TEXT_H
#define RENDER_TEXT_H
#include <locale.h>
#include <wchar.h>
#include <ft2build.h>
#include FT_FREETYPE_H
#include "rubik_types.h"
#define MAX_TEXT_LENGTH 144

void InitFreeType(TextRenderData* text_data);
void RenderTextW(const TextRenderData* text_data, const wchar_t* text, float x, float y, float scale, vec3 color);
void RenderText(const TextRenderData* text_data, const char* text_utf8, float x, float y, float scale, vec3 color);


#endif