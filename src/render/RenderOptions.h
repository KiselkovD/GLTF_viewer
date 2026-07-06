/**
 * @file RenderOptions.h
 * @brief Структура настроек рендеринга (каркас, освещение, отсечение граней).
 */

#ifndef RENDER_RENDEROPTIONS_H
#define RENDER_RENDEROPTIONS_H

struct RenderOptions {
    bool wireframe = false;
    bool lighting = true;
    bool cullFace = true;
};

#endif // RENDER_RENDEROPTIONS_H
