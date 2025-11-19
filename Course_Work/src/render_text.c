#include"render_text.h"
int ConvertToWide(const char* src, wchar_t* dest, size_t max_len) {
    mbtowc(NULL, NULL, 0);
    size_t i = 0;
    while (*src && i < max_len - 1) {
        int len = mbtowc(&dest[i], src, MB_CUR_MAX);
        if (len <= 0) break; 
        src += len;
        i++;
    }
    dest[i] = L'\0';
    return (int)i;
}

void InitFreeType(TextRenderData* text_data) {
    setlocale(LC_ALL, "");

    FT_Library ft;
    FT_Error error = FT_Init_FreeType(&ft);
    if (error)
    {
        return;
    }

    FT_Face face;
    if (FT_New_Face(ft, "fonts/font.ttf", 0, &face))
    {
        FT_Done_FreeType(ft);
        return;
    }

    FT_Set_Pixel_Sizes(face, 0, 80);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    for (wchar_t c = 32; c < CHAR_MAP_SIZE; c++) {
        if (FT_Load_Char(face, c, FT_LOAD_RENDER)) {
            continue;
        }

        GLuint texture;
        glGenTextures(1, &texture);
        glBindTexture(GL_TEXTURE_2D, texture);
        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_RED,
            face->glyph->bitmap.width,
            face->glyph->bitmap.rows,
            0,
            GL_RED,
            GL_UNSIGNED_BYTE,
            face->glyph->bitmap.buffer
        );

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        Character character = {
            texture,
            {face->glyph->bitmap.width, face->glyph->bitmap.rows},
            {face->glyph->bitmap_left, face->glyph->bitmap_top},
            (unsigned int)face->glyph->advance.x
        };

        if (c < CHAR_MAP_SIZE) {
            text_data->Characters[c] = character;
        }
    }

    FT_Done_Face(face);
    FT_Done_FreeType(ft);
}

void RenderTextW(const TextRenderData* text_data, const wchar_t* text, float x, float y, float scale, vec3 color) {
    glUseProgram(text_data->text_shader);
    glUniform3f(glGetUniformLocation(text_data->text_shader, "textColor"), color[0], color[1], color[2]);
    glActiveTexture(GL_TEXTURE0);
    glBindVertexArray(text_data->textVAO);

    for (const wchar_t* c = text; *c; ++c) {
        if (*c >= CHAR_MAP_SIZE) continue;
        Character ch = text_data->Characters[*c];

        float xpos = x + ch.Bearing[0] * scale;
        float ypos = y - (ch.Size[1] - ch.Bearing[1]) * scale;

        float w = ch.Size[0] * scale;
        float h = ch.Size[1] * scale;

        float vertices[6][4] = {
            { xpos,     ypos + h,   0.0f, 0.0f },
            { xpos,     ypos,       0.0f, 1.0f },
            { xpos + w, ypos,       1.0f, 1.0f },

            { xpos,     ypos + h,   0.0f, 0.0f },
            { xpos + w, ypos,       1.0f, 1.0f },
            { xpos + w, ypos + h,   1.0f, 0.0f }
        };

        glBindTexture(GL_TEXTURE_2D, ch.TextureID);
        glBindBuffer(GL_ARRAY_BUFFER, text_data->textVBO);
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        x += (ch.Advance >> 6) * scale;
    }

    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glUseProgram(0);
}

void RenderText(const TextRenderData* text_data, const char* text_utf8, float x, float y, float scale, vec3 color) {
    wchar_t wide_text[MAX_TEXT_LENGTH];
    ConvertToWide(text_utf8, wide_text, MAX_TEXT_LENGTH);
    RenderTextW(text_data, wide_text, x, y, scale, color);
}
