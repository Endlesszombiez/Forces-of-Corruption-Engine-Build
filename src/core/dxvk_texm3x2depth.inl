// Included in DxsoCompiler::processInstruction for DXVK 2.7.1.
// https://learn.microsoft.com/windows/win32/direct3dhlsl/texm3x2depth---ps
case DxsoOpcode::TexM3x2Depth: {
    // Like TexM3x2Tex, consume the preceding TexM3x2Pad here. Both rows
    // use the original interpolated coordinates and the same RGB source.
    if (ctx.dst.id.num < 2 || ctx.dst.id.num > 3 || ctx.src[0].id.num >= ctx.dst.id.num - 1)
        throw DxvkError("DxsoCompiler: invalid texm3x2depth register sequence");

    auto pad = ctx.dst;
    --pad.id.num;
    const DxsoRegMask xyz(true, true, true, false);
    const auto rgb = emitRegisterLoad(ctx.src[0], xyz);
    const auto z = emitDot(emitRegisterLoadTexcoord(pad, xyz), rgb).id;
    const auto w = emitDot(emitRegisterLoadTexcoord(ctx.dst, xyz), rgb).id;

    // Use 1/1 when w is zero, including 0/0. emitOutputDepthClamp
    // clamps the final depth to [0, 1] for all depth-writing shaders.
    const auto f32 = m_module.defFloatType(32);
    const auto one = m_module.constf32(1.0f);
    const auto zeroW = m_module.opFOrdEqual(m_module.defBoolType(), w, m_module.constf32(0.0f));
    const auto numerator = m_module.opSelect(f32, zeroW, one, z);
    const auto denominator = m_module.opSelect(f32, zeroW, one, w);
    DxsoBaseRegister depth = {};
    depth.id = { DxsoRegisterType::DepthOut, 0 };
    const auto output = emitGetOperandPtr(depth, nullptr);
    m_module.opStore(output.id, m_module.opFDiv(f32, numerator, denominator));
    return;
}
