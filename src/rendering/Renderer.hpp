#pragma once
#include <d2d1.h>
#include <dwrite.h>
#include <wrl.h>

class Renderer {
public:
    static Renderer& Instance();
    ID2D1Factory* GetFactory() const { return factory_.Get(); }
    IDWriteFactory* GetWriteFactory() const { return writeFactory_.Get(); }

private:
    Renderer();
    Microsoft::WRL::ComPtr<ID2D1Factory> factory_;
    Microsoft::WRL::ComPtr<IDWriteFactory> writeFactory_;
};
