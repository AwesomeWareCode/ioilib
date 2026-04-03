#include "uniform.hpp"
#include "ioilib/types.hpp"
#include <cassert>
#include <cstring>

template <typename T> static VkFormat binding_format();

template <typename T>
static VkVertexInputAttributeDescription gen_attr_desc(uint32_t i) {
  VkVertexInputAttributeDescription desc{
      .location = i,
      .binding = 1,
      .format = binding_format<T>(),
      .offset = (uint32_t)(i * sizeof(T)),
  };

  return desc;
};

#define GEN_X(x, fmt)                                                          \
  template <> VkFormat binding_format<x>() { return fmt; };

GEN_X(int8_t, VK_FORMAT_R8_SINT);
GEN_X(uint8_t, VK_FORMAT_R8_UINT);
GEN_X(int16_t, VK_FORMAT_R16_SINT);
GEN_X(uint16_t, VK_FORMAT_R16_UINT);
GEN_X(int32_t, VK_FORMAT_R32_SINT);
GEN_X(uint32_t, VK_FORMAT_R32_UINT);
GEN_X(float, VK_FORMAT_R32_SFLOAT);
GEN_X(double, VK_FORMAT_R64_SFLOAT);
GEN_X(char, VK_FORMAT_R8_SINT);
GEN_X(Vec2, VK_FORMAT_R32G32_SFLOAT);
GEN_X(Vec3, VK_FORMAT_R32G32B32_SFLOAT);
GEN_X(Vec4, VK_FORMAT_R32G32B32A32_SFLOAT);

UniformBuffer::UniformBuffer(VulkanRenderer *renderer,
                             std::vector<Variable> vars)
    : mRenderer(renderer), mVariables(vars) {

  /* If there's no variables, skip all of this and go home */
  if (vars.empty()) {
    mBuffer = NULL;
    return;
  }

  int i = 0;
  for (auto var : vars) {
    VkVertexInputAttributeDescription attr;
    VkVertexInputBindingDescription binding;

    mSize += var.size();
    switch (var.type()) {
    case Variable::Type::None:
      break;
    case Variable::Type::I8:
      attr = gen_attr_desc<int8_t>(i++);
      break;
    case Variable::Type::U8:
      attr = gen_attr_desc<uint8_t>(i++);
      break;
    case Variable::Type::I16:
      attr = gen_attr_desc<int16_t>(i++);
      break;
    case Variable::Type::U16:
      attr = gen_attr_desc<uint16_t>(i++);
      break;
    case Variable::Type::I32:
      attr = gen_attr_desc<int32_t>(i++);
      break;
    case Variable::Type::U32:
      attr = gen_attr_desc<uint32_t>(i++);
      break;
    case Variable::Type::F32:
      attr = gen_attr_desc<float>(i++);
      break;
    case Variable::Type::F64:
      attr = gen_attr_desc<double>(i++);
      break;
    case Variable::Type::Char:
      attr = gen_attr_desc<char>(i++);
      break;
    case Variable::Type::Vec2:
      attr = gen_attr_desc<Vec2>(i++);
      break;
    case Variable::Type::Vec3:
      attr = gen_attr_desc<Vec3>(i++);
      break;
    case Variable::Type::Vec4:
    case Variable::Type::Color:
    case Variable::Type::Rectangle:
      attr = gen_attr_desc<Vec4>(i++);
      break;
    case Variable::Type::ImageFormat:
    case Variable::Type::TextureFilter:
    case Variable::Type::TextureWrap:
    case Variable::Type::Texture:
    case Variable::Type::KeyboardKey:
    case Variable::Type::MouseButton:
    case Variable::Type::MouseCursor:
    case Variable::Type::GamepadButton:
    case Variable::Type::GamepadAxis:
      attr = gen_attr_desc<uint8_t>(i++);
      break;
    };
    mAttrDescs.push_back(attr);
  }

  mBindingDesc = {
      .binding = 4,
      .stride = (uint32_t)mSize,
      .inputRate = VK_VERTEX_INPUT_RATE_VERTEX,
  };

  printf("creating uniform buffer with size of %ld\n", mSize);
  mBuffer = renderer->create_buffer(mSize, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
                                    VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                                        VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

  vmaMapMemory(renderer->allocator(), mBuffer->allocation(),
               (void **)&mMappedMemory);
}

UniformBuffer::UniformBuffer(VulkanRenderer *renderer, Matrix mat4)
    : mRenderer(renderer) {

  mSize = sizeof(Matrix);
  printf("creating uniform buffer with size of %ld\n", sizeof(Matrix));
  mBuffer = renderer->create_buffer(mSize, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
                                    VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                                        VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

  vmaMapMemory(renderer->allocator(), mBuffer->allocation(),
               (void **)&mMappedMemory);
}
void UniformBuffer::update() {
  int i = 0;
  for (auto var : mVariables) {
    memcpy(mMappedMemory + i, var.value().u8, var.size());
    i += var.size();
  }
};
void UniformBuffer::write(uint8_t *data, size_t size) {
  if (mSize < size) {
    printf("%ld %ld\n", mSize, size);
    assert(mSize >= size);
  }
  memcpy(mMappedMemory, data, size);
}

UniformBuffer::~UniformBuffer() {
  auto device = mRenderer->setup()->logical_device();

  vkUnmapMemory(device, mBuffer->device_memory());

  delete mBuffer;
}

VkVertexInputBindingDescription UniformBuffer::binding_desc() {
  return mBindingDesc;
};
std::vector<VkVertexInputAttributeDescription> UniformBuffer::attr_desc() {
  return mAttrDescs;
};
