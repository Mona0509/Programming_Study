#include "swap_chain.h"
#include <cassert>

SwapChain::~SwapChain() {
	if (_swapChain) {
		_swapChain->Release();
		_swapChain = nullptr;
	}
}

[[nodiscard]] bool SwapChain::create(const DXGI& dxgi, const Window& window, const CommandQueue& commandQueue) noexcept {
	const auto [w, h] = window.size();

	_swapChainDesc = {};
	_swapChainDesc.BufferCount = 2;
	_swapChainDesc.Width = w;
	_swapChainDesc.Height = h;
	_swapChainDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	_swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	_swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
	_swapChainDesc.SampleDesc.Count = 1;

	IDXGISwapChain1* tempSwapChain{};
	{
		const auto hr = dxgi.factory()->CreateSwapChainForHwnd(commandQueue.get(), window.handle(),
															&_swapChainDesc, nullptr, nullptr, &tempSwapChain);
		if(FAILED(hr)){
			assert(false && "スワップチェインの作成に失敗");
			return false;
		}
	}

	{
		const auto hr = tempSwapChain->QueryInterface(IID_PPV_ARGS(&_swapChain));
		tempSwapChain->Release();

		if (FAILED(hr)) {
			assert(false && "スワップチェインのアップグレード失敗");
			return false;
		}

		return true;
	}
}

[[nodiscard]] IDXGISwapChain3* SwapChain::get() const noexcept {
	if (!_swapChain) {
		assert(false && "スワップチェインが未作成です");
	}
	return _swapChain;
}

[[nodiscard]] const DXGI_SWAP_CHAIN_DESC1& SwapChain::getDesc() const noexcept {
	if (!_swapChain) {
		assert(false && "スワップチェインが未作成です");
	}
	return  _swapChainDesc;
}
