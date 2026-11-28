#include "DXGI.h"
#include <cassert>

#pragma comment(lib, "dxgi.lib")

DXGI::~DXGI() {
    if (_dxgiFactory) {
        _dxgiFactory->Release();
        _dxgiFactory = nullptr;
    }

    if (_dxgiAdapter) {
        _dxgiAdapter->Release();
        _dxgiAdapter = nullptr;
    }
}

[[nodiscard]] bool DXGI::setDisplayAdapter() noexcept {
#if _DEBUG

    ID3D12Debug* debug;
    if (SUCCEEDED(D3D12GetDebugInterface(IID_PPV_ARGS(&debug)))) {
        debug->EnableDebugLayer();
    }
#endif

    {
        UINT createFactoryFlags = 0;
#if  _DEBUG
        createFactoryFlags |= ~DXGI_CREATE_FACTORY_DEBUG;

#endif
        const auto hr = CreateDXGIFactory2(createFactoryFlags, IID_PPV_ARGS(&_dxgiFactory));
        if (FAILED(hr)) {
            assert(false && "DXGIファクトリーの作成に失敗");
            return false;
        }

        // アダプタの取得
        {
            auto select = 0;
            IDXGIAdapter1* dxgiAdapter{};

            while (_dxgiFactory->EnumAdapters1(select, &dxgiAdapter) != DXGI_ERROR_NOT_FOUND)
            {
                DXGI_ADAPTER_DESC1 desc{};
                dxgiAdapter->GetDesc1(&desc);

                select++;

                if (desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) {
                    dxgiAdapter->Release();
                    continue;
                }

                _dxgiAdapter = dxgiAdapter;
                break;
            }

            if (!_dxgiAdapter) {
                assert(false && "アダプタの取得に失敗");
                return false;
            }
        }

        return true;
    }
}

[[nodiscard]] IDXGIFactory4* DXGI::factory() const noexcept {
    if (!_dxgiFactory) {
        assert(false && "DXGIファクトリーが未作成です");
    }

    return _dxgiFactory;
}

[[nodiscard]] IDXGIAdapter1* DXGI::displayAdapter() const noexcept {
    if (!_dxgiAdapter) {
        assert(false && "ディスプレイアダプターが未作成です");
    }

    return _dxgiAdapter;
}



