#include "../window/window.h"

#include "../directx/device.h"
#include "../directx/DXGI.h"
#include "../directx/command_allocator.h"
#include "../directx/command_list.h"
#include "../directx/command_queue.h"
#include "../directx/swap_chain.h"
#include "../directx/descriptor_heap.h"
#include "../directx/render_target.h"
#include "../directx/fence.h"
#include "../directx/root_signature.h"
#include "../directx/shader.h"
#include "../directx/pipline_state_object.h"

#include "../draw_resource/TrianlePolygon.h"

#include <cassert>

class Application final {
public:
	Application() = default;
	~Application() = default;

	[[nodiscard]] bool initialize(HINSTANCE instance)noexcept {
		if (S_OK != _windowInstance.create(instance, 1280, 720, "MyApp")) {
			assert(false && "ウィンドウの生成に失敗しました");
			return false;
		}

		if (!_dxgiInstance.setDisplayAdapter()) {
			assert(false && "DXGIのアダプタ設定に失敗しました");
			return false;
		}

		if (!_deviceInstance.create(_dxgiInstance)) {
			assert(false && "デバイスの作成に失敗しました");
			return false;
		}

		if (!_commandQueueInstance.create(_deviceInstance)) {
			assert(false && "コマンドキューの作成に失敗しました");
			return false;
		}

		if (!_swapChainInstance.create(_dxgiInstance,_windowInstance,_commandQueueInstance)) {
			assert(false && "スワップチェインの作成に失敗しました");
			return false;
		}

		if (!_descriptorHeapInstance.create(_deviceInstance,D3D12_DESCRIPTOR_HEAP_TYPE_RTV, _swapChainInstance.getDesc().BufferCount)) {
			assert(false && "ディスクリプタヒープの作成に失敗しました");
			return false;
		}

		if (!_renderTargerInstance.createBackBuffer(_deviceInstance,_swapChainInstance,_descriptorHeapInstance)) {
			assert(false && "レンダーターゲットの作成に失敗しました");
			return false;
		}

		if (!_commandAllocatorInstance[0].create(_deviceInstance,D3D12_COMMAND_LIST_TYPE_DIRECT)) {
			assert(false && "コマンドアロケータの作成に失敗しました");
			return false;
		}

		if (!_commandAllocatorInstance[1].create(_deviceInstance, D3D12_COMMAND_LIST_TYPE_DIRECT)) {
			assert(false && "コマンドアロケータの作成に失敗しました");
			return false;
		}

		if (!_commandListInstance.create(_deviceInstance,_commandAllocatorInstance[0])) {
			assert(false && "コマンドリストの作成に失敗しました");
			return false;
		}

		if (!_fenceInstance.create(_deviceInstance)) {
			assert(false && "フェンスの作成に失敗しました");
			return false;
		}

		if (!_trianglePolygonInstance.create(_deviceInstance)) {
			assert(false && "三角形ポリゴンの作成に失敗しました");
			return false;
		}

		if (!_rootSignatureInstance.create(_deviceInstance)) {
			assert(false && "ルートシグネチャの作成に失敗しました");
			return false;
		}

		if (!_shaderInstance.create(_deviceInstance)) {
			assert(false && "シェーダーの作成に失敗しました");
			return false;
		}

		if (!_piplineStateObjectInstance.create(_deviceInstance,_shaderInstance,_rootSignatureInstance)) {
			assert(false && "パイプラインステートオブジェクトの作成に失敗しました");
			return false;
		}

		return true;
	}

	void loop()noexcept {
		while (_windowInstance.messageLoop()) {
			const auto backBufferIndex = _swapChainInstance.get()->GetCurrentBackBufferIndex();

			if (_frameFenceValue[backBufferIndex] != 0) {
				_fenceInstance.wait(_frameFenceValue[backBufferIndex]);
			}

			_commandAllocatorInstance[backBufferIndex].reset();
			_commandListInstance.reset(_commandAllocatorInstance[backBufferIndex]);

			auto pToRT = resourceBarrier(_renderTargerInstance.get(backBufferIndex), D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET);
			_commandListInstance.get()->ResourceBarrier(1, &pToRT);

			D3D12_CPU_DESCRIPTOR_HANDLE handles[] = { _renderTargerInstance.getDescriptorHandle(_deviceInstance, _descriptorHeapInstance,backBufferIndex) };
			_commandListInstance.get()->OMSetRenderTargets(1, handles,false,nullptr);

			const float clearColor[] = { 0.2f, 0.2f, 0.2f, 1.0f };
			_commandListInstance.get()->ClearRenderTargetView(handles[0], clearColor, 0, nullptr);

			_commandListInstance.get()->SetPipelineState(_piplineStateObjectInstance.get());
			_commandListInstance.get()->SetGraphicsRootSignature(_rootSignatureInstance.get());

			const auto [w, h] = _windowInstance.size();
			D3D12_VIEWPORT viewport{};
			viewport.TopLeftX = 0.0f;
			viewport.TopLeftY = 0.0f;
			viewport.Width = static_cast<float>(w);
			viewport.Height = static_cast<float>(h);
			viewport.MinDepth = 0.0f;
			viewport.MaxDepth = 1.0f;
			_commandListInstance.get()->RSSetViewports(1, &viewport);

			D3D12_RECT scissorRect{};
			scissorRect.left = 0;
			scissorRect.top = 0;
			scissorRect.right = w;
			scissorRect.bottom = h;
			_commandListInstance.get()->RSSetScissorRects(1, &scissorRect);

			_trianglePolygonInstance.draw(_commandListInstance);

			auto rtToP = resourceBarrier(_renderTargerInstance.get(backBufferIndex), D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT);
			_commandListInstance.get()->ResourceBarrier(1, &rtToP);

			_commandListInstance.get()->Close();

			ID3D12CommandList* ppCommandLists[] = { _commandListInstance.get() };
			_commandQueueInstance.get()->ExecuteCommandLists(_countof(ppCommandLists), ppCommandLists);

			_swapChainInstance.get()->Present(1, 0);

			_commandQueueInstance.get()->Signal(_fenceInstance.get(), _nextFenceValue);
			_frameFenceValue[backBufferIndex] = _nextFenceValue;
			_nextFenceValue++;
		}
	}

	D3D12_RESOURCE_BARRIER resourceBarrier(ID3D12Resource* resource, D3D12_RESOURCE_STATES from, D3D12_RESOURCE_STATES to) noexcept {
		D3D12_RESOURCE_BARRIER barrier{};
		barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
		barrier.Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
		barrier.Transition.pResource = resource;
		barrier.Transition.StateBefore = from;
		barrier.Transition.StateAfter = to;
		barrier.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;

		return barrier;
	}

private:
	Window _windowInstance{};
	DXGI _dxgiInstance{};
	Device _deviceInstance{};
	CommandQueue _commandQueueInstance{};
	SwapChain _swapChainInstance{};
	DescriptorHeap _descriptorHeapInstance{};
	RenderTarget _renderTargerInstance{};
	CommandAllocator _commandAllocatorInstance[2]{};
	CommandList _commandListInstance{};

	Fence _fenceInstance{};
	UINT64 _frameFenceValue[2]{};
	UINT64 _nextFenceValue = 1;

	RootSignature _rootSignatureInstance{};
	Shader _shaderInstance{};
	PiplineStateObject _piplineStateObjectInstance{};
	TrianlePolygon _trianglePolygonInstance{};
};


int WINAPI WinMain(
	HINSTANCE hInstance, 
	HINSTANCE hPrevInstance, 
	LPSTR lpCmdLine, 
	int nCmdShow
) {
	Application app;

	if (!app.initialize(hInstance)) {
		assert(false && "アプリケーションの初期化に失敗しました");
	}

	app.loop();

	return 0;
}