//***************************************************************************************
// d3dApp.cpp by Frank Luna (C) 2015 All Rights Reserved.
//***************************************************************************************

#include <DirectXMath.h>
#include <DirectXPackedVector.h>

import std;

using namespace std;
using namespace DirectX;
using namespace DirectX::PackedVector;

// __m128 is the underlying type of XMVECTOR. However, it's not a user-defined type, so we wrap it
// in a struct to allow us to specialize an std::formatter for it.
struct VecFmt
{
	DirectX::XMVECTOR V;
};

// Specialize an std::formatter for VecFmt to allow printing XMVECTOR values with std::println.
namespace std
{
    template<>
	struct formatter<VecFmt> : formatter<string>
	{
		auto format(const VecFmt& v, format_context& ctx) const -> decltype(ctx.out())
		{
            auto dest = DirectX::XMFLOAT3{};
            DirectX::XMStoreFloat3(&dest, v.V);
			return formatter<string>::format(std::format("({:.3f}, {:.3f}, {:.3f})", dest.x, dest.y, dest.z), ctx);
		}
	};
}

auto main() -> int
{
    // Check support for SSE2 (Pentium4, AMD K8, and above).
    if (not XMVerifyCPUSupport())
    {
		std::println("DirectXMath not supported");
        return 0;
    }

    auto n = XMVectorSet(1.0f, 0.0f, 0.0f, 0.0f);
    auto u = XMVectorSet(1.0f, 2.0f, 3.0f, 0.0f);
    auto v = XMVectorSet(-2.0f, 1.0f, -3.0f, 0.0f);
    auto w = XMVectorSet(0.707f, 0.707f, 0.0f, 0.0f);

    // Vector addition: XMVECTOR operator + 
    auto a = u + v;

    // Vector subtraction: XMVECTOR operator - 
    auto b = u - v;

    // Scalar multiplication: XMVECTOR operator * 
    auto c = 10.0f * u;

    // ||u||
    auto L = XMVector3Length(u);

    // d = u / ||u||
    auto d = XMVector3Normalize(u);

    // s = u dot v
    auto s = XMVector3Dot(u, v);

    // e = u x v
    auto e = XMVector3Cross(u, v);

    // Find proj_n(w) and perp_n(w)
    auto projW = XMVECTOR{};
    auto perpW = XMVECTOR{};
    XMVector3ComponentsFromNormal(&projW, &perpW, w, n);

    // Does projW + perpW == w?
    auto equal = XMVector3Equal(projW + perpW, w) != 0;
    auto notEqual = XMVector3NotEqual(projW + perpW, w) != 0;

    // The angle between projW and perpW should be 90 degrees.
    auto angleVec = XMVector3AngleBetweenVectors(projW, perpW);
    auto angleRadians = XMVectorGetX(angleVec);
    auto angleDegrees = XMConvertToDegrees(angleRadians);

    std::println("u                   = {}", VecFmt{u});
    std::println("v                   = {}", VecFmt{v});
    std::println("w                   = {}", VecFmt{w});
    std::println("n                   = {}", VecFmt{n});
    std::println("a = u + v           = {}", VecFmt{a});
    std::println("b = u - v           = {}", VecFmt{b});
    std::println("c = 10 * u          = {}", VecFmt{c});
    std::println("d = u / ||u||       = {}", VecFmt{d});
    std::println("e = u x v           = {}", VecFmt{e});
    std::println("L  = ||u||          = {}", VecFmt{L});
    std::println("s = u.v             = {}", VecFmt{s});
    std::println("projW               = {}", VecFmt{projW});
    std::println("perpW               = {}", VecFmt{perpW});
    std::println("projW + perpW == w  = {}", equal);
    std::println("projW + perpW != w  = {}", notEqual);
    std::println("angle               = {}", angleDegrees);

    return 0;
}
