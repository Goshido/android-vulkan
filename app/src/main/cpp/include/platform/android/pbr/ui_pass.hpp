#ifndef PBR_UI_PASS_HPP
#define PBR_UI_PASS_HPP


#include "font_storage.hpp"
#include "sampler_manager.hpp"
#include "types.hpp"
#include "uniform_pool.hpp"
#include "ui_program.hpp"
#include "ui_vertex_info.hpp"

GX_DISABLE_COMMON_WARNINGS

#include <span>

GX_RESTORE_WARNING_STATE


namespace pbr {

class UIPass final
{
    public:
        using UIBufferResponse = std::optional<UIBufferStreams>;

    private:
        class CommonDescriptorSet final
        {
            public:
                VkDescriptorSet                         _descriptorSet = VK_NULL_HANDLE;
                VkDescriptorImageInfo                   _imageInfo {};
                UIPassCommonDescriptorSetLayout         _layout {};
                VkWriteDescriptorSet                    _write {};
                VkCommandPool                           _pool = VK_NULL_HANDLE;
                VkFence                                 _fence = VK_NULL_HANDLE;
                android_vulkan::Texture2D               _textLUT {};

            public:
                explicit CommonDescriptorSet () = default;

                CommonDescriptorSet ( CommonDescriptorSet const & ) = delete;
                CommonDescriptorSet &operator = ( CommonDescriptorSet const & ) = delete;

                CommonDescriptorSet ( CommonDescriptorSet && ) = delete;
                CommonDescriptorSet &operator = ( CommonDescriptorSet && ) = delete;

                ~CommonDescriptorSet () = default;

                [[nodiscard]] bool Init ( android_vulkan::Renderer &renderer,
                    VkDescriptorPool descriptorPool,
                    SamplerManager const &samplerManager
                ) noexcept;

                void Destroy ( android_vulkan::Renderer &renderer ) noexcept;
                [[nodiscard]] bool Update ( android_vulkan::Renderer &renderer, VkImageView currentAtlas ) noexcept;

            private:
                [[nodiscard]] bool FreeTransferResources ( android_vulkan::Renderer &renderer ) noexcept;
        };

        class BufferStream final
        {
            private:
                constexpr static size_t UI_VERTEX_INDEX = 1UZ;

            private:
                VkBuffer                                _buffer = VK_NULL_HANDLE;
                uint8_t                                 *_data = nullptr;
                VkDeviceMemory                          _memory = VK_NULL_HANDLE;
                VkDeviceSize                            _memoryOffset = 0UZ;
                VkDeviceSize                            _offsets[ 2UZ ] = { 0UZ, 0UZ };

            public:
                explicit BufferStream () = default;

                BufferStream ( BufferStream const & ) = delete;
                BufferStream &operator = ( BufferStream const & ) = delete;

                BufferStream ( BufferStream && ) = delete;
                BufferStream &operator = ( BufferStream && ) = delete;

                ~BufferStream () = default;

                void Bind ( VkCommandBuffer commandBuffer ) noexcept;
                [[nodiscard]] bool Init ( android_vulkan::Renderer &renderer ) noexcept;
                void Destroy ( android_vulkan::Renderer &renderer ) noexcept;
                [[nodiscard]] UIBufferResponse GetData ( size_t startIndex, size_t neededVertices ) const noexcept;
        };

        class ImageDescriptorSets final
        {
            public:
                size_t                                  _commitIndex = 0UZ;
                size_t                                  _startIndex = 0UZ;
                size_t                                  _written = 0UZ;

                std::vector<VkDescriptorSet>            _descriptorSets {};
                UIPassImageDescriptorSetLayout          _layout {};

                std::vector<VkDescriptorImageInfo>      _imageInfo {};
                std::vector<VkWriteDescriptorSet>       _writeSets {};

                VkDescriptorSet                         _transparent = VK_NULL_HANDLE;

            public:
                explicit ImageDescriptorSets () = default;

                ImageDescriptorSets ( ImageDescriptorSets const & ) = delete;
                ImageDescriptorSets &operator = ( ImageDescriptorSets const & ) = delete;

                ImageDescriptorSets ( ImageDescriptorSets && ) = delete;
                ImageDescriptorSets &operator = ( ImageDescriptorSets && ) = delete;

                ~ImageDescriptorSets () = default;

                [[nodiscard]] bool Init ( VkDevice device,
                    VkDescriptorPool descriptorPool,
                    VkImageView transparent
                ) noexcept;

                void Destroy ( VkDevice device ) noexcept;

                void Commit ( VkDevice device ) noexcept;
                void Push ( VkImageView view ) noexcept;
        };

        struct InUseImageTracker final
        {
            using Entry = std::unordered_map<Texture2DRef, size_t>;

            Entry                                       _registry[ FIF_COUNT ];

            void Destroy () noexcept;

            void CollectGarbage ( size_t commandBufferIndex ) noexcept;
            void MarkInUse ( Texture2DRef const &texture, size_t commandBufferIndex ) noexcept;
        };

        struct Job final
        {
            Texture2DRef const                          *_texture = nullptr;
            uint32_t                                    _vertices = 0U;
        };

    private:
        GXVec2                                          _bottomRight {};
        float                                           _brightnessBalance = 0.0F;

        VkExtent2D                                      _currentResolution
        {
            .width = 0U,
            .height = 0U
        };

        UIPassTransformDescriptorSetLayout              _transformLayout {};

        CommonDescriptorSet                             _commonDescriptorSet {};
        VkDescriptorPool                                _descriptorPool = VK_NULL_HANDLE;
        ImageDescriptorSets                             _imageDescriptorSets {};
        InUseImageTracker                               _inUseImageTracker {};

        size_t                                          _readVertexIndex = 0UZ;
        size_t                                          _writeVertexIndex = 0UZ;

        FontStorage                                     _fontStorage {};

        std::vector<Job>                                _jobs {};

        BufferStream                                    _uiVertices {};

        UIProgram                                       _program {};
        VkDescriptorSet                                 _transformDescriptorSet = VK_NULL_HANDLE;

        bool                                            _isTransformChanged = false;

        UniformPool                                     _uniformPool
        {
            eUniformSize::Nanoscopic_64KB,
            VK_PIPELINE_STAGE_VERTEX_SHADER_BIT
        };

    public:
        explicit UIPass () = default;

        UIPass ( UIPass const & ) = delete;
        UIPass &operator = ( UIPass const & ) = delete;

        UIPass ( UIPass && ) = delete;
        UIPass &operator = ( UIPass && ) = delete;

        ~UIPass () = default;

        [[nodiscard]] bool Execute ( VkCommandBuffer commandBuffer, size_t commandBufferIndex ) noexcept;

        [[nodiscard]] FontStorage &GetFontStorage () noexcept;
        [[nodiscard]] size_t GetUsedVertexCount () const noexcept;

        [[nodiscard]] bool OnInitDevice ( android_vulkan::Renderer &renderer,
            SamplerManager const &samplerManager,
            VkImageView transparent
        ) noexcept;

        void OnDestroyDevice ( android_vulkan::Renderer &renderer ) noexcept;

        [[nodiscard]] bool OnSwapchainCreated ( android_vulkan::Renderer &renderer,
            VkRenderPass renderPass,
            uint32_t subpass
        ) noexcept;

        void OnSwapchainDestroyed () noexcept;

        void RequestEmptyUI () noexcept;
        [[nodiscard]] UIBufferResponse RequestUIBuffer ( size_t neededVertices ) noexcept;

        [[nodiscard]] bool SetBrightness ( android_vulkan::Renderer &renderer,
            VkRenderPass renderPass,
            uint32_t subpass,
            float brightnessBalance
        ) noexcept;

        void SubmitBorder () noexcept;
        void SubmitImage ( Texture2DRef const &texture ) noexcept;
        void SubmitRectangle () noexcept;
        void SubmitText ( size_t usedVertices ) noexcept;

        [[nodiscard]] bool UploadGPUData ( android_vulkan::Renderer &renderer,
            VkCommandBuffer commandBuffer,
            size_t framebufferIndex
        ) noexcept;

        static void AppendBorder ( UIVertexStream0 *stream0,
            UIVertexStream1 *stream1,
            GXColorUNORM color,
            GXVec2 const &innerTopLeft,
            GXVec2 const &innerBottomRight,
            float width
        ) noexcept;

        static void AppendImage ( UIVertexStream0 *stream0,
            UIVertexStream1 *stream1,
            GXColorUNORM color,
            GXVec2 const &topLeft,
            GXVec2 const &bottomRight
        ) noexcept;

        static void AppendRectangle ( UIVertexStream0 *stream0,
            UIVertexStream1 *stream1,
            GXColorUNORM color,
            GXVec2 const &topLeft,
            GXVec2 const &bottomRight
        ) noexcept;

        static void AppendText ( UIVertexStream0 *stream0,
            UIVertexStream1 *stream1,
            GXColorUNORM color,
            GXVec2 const &topLeft,
            GXVec2 const &bottomRight,
            android_vulkan::Half2 const &glyphTopLeft,
            android_vulkan::Half2 const &glyphBottomRight,
            uint8_t atlasLayer
        ) noexcept;

        static void ReleaseImage ( Texture2DRef const &image ) noexcept;
        [[nodiscard]] static std::optional<Texture2DRef const> RequestImage ( std::string const &asset ) noexcept;

        [[nodiscard]] constexpr static size_t GetVerticesPerBorder () noexcept
        {
            return 24UZ;
        }

        [[nodiscard]] constexpr static size_t GetVerticesPerRectangle () noexcept
        {
            return 6UZ;
        }

    private:
        void SubmitNonImage ( size_t usedVertices ) noexcept;
        void UpdateTransform ( android_vulkan::Renderer &renderer, VkCommandBuffer commandBuffer ) noexcept;
};

} // namespace pbr


#endif // PBR_UI_PASS_HPP
