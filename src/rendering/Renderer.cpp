#include "Renderer.hpp"
Renderer& Renderer::Instance() {
    static Renderer instance;
    return instance;
}
Renderer::Renderer() {
    D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &factory_);
    DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                       (IUnknown**)&writeFactory_);
}
