struct NullDevice : public nemi::gfx::Device {
public:
    struct Tex { nemi::gfx::TextureDesc desc; std::vector<float> data; };
    std::vector<Tex> textures;
    const nemi::gfx::DeviceInfo& info() const override { return info_; }
    nemi::gfx::BufferHandle createBuffer(const nemi::gfx::BufferDesc&) override { return {++next_}; }
    void updateBuffer(nemi::gfx::BufferHandle, const void*, size_t, size_t) override {}
    void destroyBuffer(nemi::gfx::BufferHandle) override {}
    nemi::gfx::TextureHandle createTexture(const nemi::gfx::TextureDesc& d) override {
        Tex t; t.desc = d;
        if (d.format == nemi::gfx::PixelFormat::RGBA32F && d.data) {
            const float* f = static_cast<const float*>(d.data);
            t.data.assign(f, f + size_t(d.width) * size_t(d.height) * 4);
        }
        textures.push_back(std::move(t));
        return {uint32_t(textures.size())};
    }
    void updateTexture(nemi::gfx::TextureHandle, int, int, int, int, const void*, int) override {}
    void destroyTexture(nemi::gfx::TextureHandle) override {}
    nemi::gfx::ShaderHandle createShader(const nemi::gfx::ShaderDesc&) override { return {++next_}; }
    void destroyShader(nemi::gfx::ShaderHandle) override {}
    nemi::gfx::PipelineHandle createPipeline(const nemi::gfx::PipelineDesc&) override { return {++next_}; }
    void destroyPipeline(nemi::gfx::PipelineHandle) override {}
    const std::string& lastError() const override { return err_; }
    void beginFrame(int, int) override {}
    void endFrame() override {}
    void beginPass(const nemi::gfx::PassDesc&) override {}
    void endPass() override {}
    void setViewport(const nemi::gfx::Rect&) override {}
    void setScissor(const nemi::gfx::Rect&) override {}
    void setPipeline(nemi::gfx::PipelineHandle) override {}
    void setVertexBuffer(nemi::gfx::BufferHandle, size_t) override {}
    void setIndexBuffer(nemi::gfx::BufferHandle, size_t) override {}
    void setTexture(int, nemi::gfx::TextureHandle) override {}
    void setUniforms(int, const void*, size_t) override {}
    void draw(uint32_t, uint32_t) override {}
    void drawIndexed(uint32_t, uint32_t, int32_t, uint32_t) override {}
private:
    nemi::gfx::DeviceInfo info_;
    std::string err_;
    uint32_t next_ = 0;
};
