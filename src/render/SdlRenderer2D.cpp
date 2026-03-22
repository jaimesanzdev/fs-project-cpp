#include "SdlRenderer2D.h"
#include <algorithm>
#include <cmath> // lrint, floor

SdlRenderer2D::SdlRenderer2D(SDL_Renderer* r, int vw, int vh)
: r_(r), vw_(vw), vh_(vh) {
    SDL_SetRenderVSync(r_, 1);  // <- añade esta línea

    target_ = SDL_CreateTexture(
        r_, SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_TARGET, vw_, vh_
    );

    SDL_SetTextureScaleMode(target_, SDL_SCALEMODE_NEAREST);
    SDL_GetCurrentRenderOutputSize(r_, &winW_, &winH_);
    RecomputeDestinationRect(winW_, winH_);
}

void SdlRenderer2D::OnWindowResized(int winW, int winH) {
    winW_ = winW;
    winH_ = winH;
    RecomputeDestinationRect(winW_, winH_);
}

void SdlRenderer2D::RecomputeDestinationRect(int winW, int winH) {
    if (winW <= 0 || winH <= 0) {
        dst_ = SDL_FRect{0, 0, 0, 0};
        scale_ = 1;
        return;
    }

    // calcular scale en float y usar floor para no pasar del tamaño de la ventana
    const float fx = float(winW) / float(vw_);
    const float fy = float(winH) / float(vh_);
    int scaleX = int(std::floor(fx));
    int scaleY = int(std::floor(fy));
    if (scaleX < 1) scaleX = 1;
    if (scaleY < 1) scaleY = 1;
    scale_ = std::max(1, std::min(scaleX, scaleY));

    const int dstW = vw_ * scale_;
    const int dstH = vh_ * scale_;

    // Centrar usando float y redondeo al entero más cercano para evitar bias
    const float fxOff = (float(winW) - float(dstW)) * 0.5f;
    const float fyOff = (float(winH) - float(dstH)) * 0.5f;

    const int dstX = int(std::lrint(fxOff));
    const int dstY = int(std::lrint(fyOff));

    dst_ = SDL_FRect{ (float)dstX, (float)dstY, (float)dstW, (float)dstH };
}

ScreenMargins SdlRenderer2D::Margins() const {
    ScreenMargins m{};
    m.left   = dst_.x;
    m.top    = dst_.y;
    m.right  = (float)winW_ - (dst_.x + dst_.w);
    m.bottom = (float)winH_ - (dst_.y + dst_.h);
    return m;
}

void SdlRenderer2D::BeginFrame(Color clear) {
    // 1) Dibujar al target (resolución interna)
    SDL_SetRenderTarget(r_, target_);
    SDL_SetRenderDrawColor(r_, clear.r, clear.g, clear.b, clear.a);
    SDL_RenderClear(r_);
}

void SdlRenderer2D::FillRect(int x, int y, int w, int h, Color c) {
    SDL_FRect rect{ (float)x, (float)y, (float)w, (float)h };
    SDL_SetRenderDrawColor(r_, c.r, c.g, c.b, c.a);

    if (c.a < 255) {
        SDL_SetRenderDrawBlendMode(r_, SDL_BLENDMODE_BLEND);
        SDL_RenderFillRect(r_, &rect);
        SDL_SetRenderDrawBlendMode(r_, SDL_BLENDMODE_NONE);
    } else {
        SDL_RenderFillRect(r_, &rect);
    }
}

// NUEVO: termina el frame del juego pero NO hace Present.
// Aquí es donde dejamos el backbuffer listo para que el overlay dibuje encima.
void SdlRenderer2D::EndFrameNoPresent() {
    // 2) Volver a la ventana (render target = nullptr)
    SDL_SetRenderTarget(r_, nullptr);

    // 3) Pintar fondo negro (barras)
    SDL_SetRenderDrawColor(r_, 0, 0, 0, 255);
    SDL_RenderClear(r_);

    // 4) Copiar el target escalado al rect destino centrado (viewport)
    SDL_RenderTexture(r_, target_, nullptr, &dst_);
}

// NUEVO: Present separado para poder meter overlays entre medias
void SdlRenderer2D::Present() {
    SDL_RenderPresent(r_);
}

// Wrapper para mantener compatibilidad con tu main actual.
// Cuando integremos VirtualPad, usaremos EndFrameNoPresent() + overlay + Present().
void SdlRenderer2D::EndFrame() {
    EndFrameNoPresent();

    // Por compatibilidad mostramos el debug aquí si alguien usa EndFrame()
    DebugDrawViewportOverlay();

    Present();
}

void SdlRenderer2D::DebugDrawViewportOverlay() {
    // Estamos en ventana real (render target nullptr)
    // Dibujar borde del viewport en blanco
    SDL_SetRenderDrawColor(r_, 255, 255, 255, 255);
    SDL_FRect r = dst_;
    SDL_RenderRect(r_, &r);

    // Tint suave en márgenes (para ver dónde iría el pad)
    SDL_SetRenderDrawBlendMode(r_, SDL_BLENDMODE_BLEND);

    const auto m = Margins();

    // Left margin
    if (m.left > 0) {
        SDL_SetRenderDrawColor(r_, 255, 0, 0, 60);
        SDL_FRect a{0, 0, m.left, (float)winH_};
        SDL_RenderFillRect(r_, &a);
    }
    // Right margin
    if (m.right > 0) {
        SDL_SetRenderDrawColor(r_, 0, 255, 0, 60);
        SDL_FRect a{dst_.x + dst_.w, 0, m.right, (float)winH_};
        SDL_RenderFillRect(r_, &a);
    }
    // Top margin
    if (m.top > 0) {
        SDL_SetRenderDrawColor(r_, 0, 0, 255, 60);
        SDL_FRect a{0, 0, (float)winW_, m.top};
        SDL_RenderFillRect(r_, &a);
    }
    // Bottom margin
    if (m.bottom > 0) {
        SDL_SetRenderDrawColor(r_, 255, 255, 0, 60);
        SDL_FRect a{0, dst_.y + dst_.h, (float)winW_, m.bottom};
        SDL_RenderFillRect(r_, &a);
    }

    SDL_SetRenderDrawBlendMode(r_, SDL_BLENDMODE_NONE);
}