#include "shader.h"
#include <cassert>
#include <string>

#include <D3Dcompiler.h>
#pragma comment(lib, "d3dcompiler.lib")

Shader::~Shader() {
	if (_vertexShader) {
		_vertexShader->Release();
		_vertexShader = nullptr;
	}

	if (_pixelShader) {
		_pixelShader->Release();
		_pixelShader = nullptr;
	}
}

[[nodiscard]] bool Shader::create(const Device& device)noexcept {
	const std::string filePath = "asset/shader.hlsl";
	const std::wstring temp = std::wstring(filePath.begin(), filePath.end());
	ID3DBlob* error{};

	auto res = D3DCompileFromFile(temp.data(), nullptr, nullptr, "vs", "vs_5_0", D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION, 0, &_vertexShader, &error);
	if (FAILED(res)) {
		char* p = static_cast<char*>(error->GetBufferPointer());
		assert(false && "頂点シェーダのコンパイルに失敗しました");
	}
	res = D3DCompileFromFile(temp.data(), nullptr, nullptr, "ps", "ps_5_0", D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION, 0, &_pixelShader, &error);
	if (FAILED(res)) {
		char* p = static_cast<char*>(error->GetBufferPointer());
		assert(false && "ピクセルシェーダのコンパイルに失敗しました");
	}

	if (error) {
		error->Release();
	}

	return true;
}

[[nodiscard]] ID3DBlob* Shader::vertexShader()const noexcept {
	if (!_vertexShader) {
		assert(false && "頂点シェーダが未作成です");
	}

	return _vertexShader;
}

[[nodiscard]] ID3DBlob* Shader::pixelShader()const noexcept {
	if (!_pixelShader) {
		assert(false && "ピクセルシェーダが未作成です");
	}

	return _pixelShader;
}

