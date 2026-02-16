#include "../../../../renderer/vulkan/setup/vsetup.hpp"
#include "../../../../renderer/vulkan/vulkan.hpp"
#include "../../../shared/window.hpp"
#include "ioilib/types.hpp"
#include "ioilib/utils/panic.hpp"
#include "ioilib/utils/print.hpp"
#include <cstdint>
#include <ioilib/window.hpp>
#include <optional>
#include <vector>
#include <vulkan/vulkan_core.h>

extern "C" {
typedef struct drm_window_rs_t drm_window_rs;
drm_window_rs *new_drm_window(const char *card, int width, int height);
void drop_drm_window(drm_window_rs *);
typedef struct dispatch_table_t {
  void (*prepare)(drm_window_rs *);
  void (*wait_vblank)(drm_window_rs *);
  void (*set_crtc)(drm_window_rs *);
  int32_t (*drm_fd)(drm_window_rs *);
  uint32_t (*connector_id)(drm_window_rs *);
  uint32_t (*plane_index)(drm_window_rs *);
  uint32_t (*width)(drm_window_rs *);
  uint32_t (*height)(drm_window_rs *);
  bool (*should_close)(drm_window_rs *);
  bool (*is_fullscreen)(drm_window_rs *);
  void (*toggle_fullscreen)(drm_window_rs *);
  void (*get_mouse_position)(drm_window_rs *, float *x, float *y);
  void (*get_mouse_delta)(drm_window_rs *, float *x, float *y);
  void (*get_mouse_wheel_move)(drm_window_rs *, float *x, float *y);
} dispatch_table;
dispatch_table drm_window_dp_table();
}

class DRMWindow : public DesktopPlatform {
  dispatch_table mDispatchTable;
  WindowFlags mFlags;

  drm_window_rs *mDRMWindowRS = nullptr;

  VkDisplayKHR mDRMDisplay = nullptr;
  VkDisplayModeKHR mDRMDisplayMode = nullptr;

  vkInstanceHolder mVkInstanceHolder = nullptr;
  VkSurfaceKHR mVKSurface = nullptr;

  PFN_vkGetDrmDisplayEXT mVkGetDrmDisplayEXT = nullptr;

  DRMWindow(std::string title, WindowFlags flags, int width, int height)
      : mFlags(flags), mDispatchTable(drm_window_dp_table()) {
    // in Debug mode, we want to request validation layers.
#ifdef IOILIB_DEBUG
#define ENABLE_VALIDATION true
#else
#define ENABLE_VALIDATION false
#endif

    println("debug build: {}", ENABLE_VALIDATION ? "true" : "false");
#ifdef IOILIB_DEBUG
    mVkInstanceHolder = new_instance_holder(nullptr, true);
#else
    mVkInstanceHolder = new_instance_holder(nullptr, false);
#endif
  };

public:
  static std::optional<DRMWindow *> init(std::string title, WindowFlags flags,
                                         int width, int height) {
    auto d = new DRMWindow(title, flags, width, height);

    d->mVkGetDrmDisplayEXT = (PFN_vkGetDrmDisplayEXT)vkGetInstanceProcAddr(
        d->vk_instance(), "vkGetDrmDisplayEXT");
    if (!d->mVkGetDrmDisplayEXT) {
      println("vkGetDrmDisplayEXT not found");
      delete d;
      return {};
    } else {
      return d;
    }
  }
  ~DRMWindow() { drop_drm_window(mDRMWindowRS); };
  DRMWindow(const DRMWindow &) = delete;
  DRMWindow &operator=(const DRMWindow &) = delete;

  Renderer *get_renderer(size_t idx) override {
    auto inst = instance_holder_get_instance(mVkInstanceHolder);

    // enumerate physical devices to find the one matching the given
    // gbm device.
    std::vector<VkPhysicalDevice> physDevices;
    uint32_t physDeviceNum;
    VK_CMD(vkEnumeratePhysicalDevices(inst, &physDeviceNum, NULL));
    physDevices.resize(physDeviceNum);
    VK_CMD(
        vkEnumeratePhysicalDevices(inst, &physDeviceNum, physDevices.data()));

    if (physDevices.size() < 0) {
      panic("ioilib: no physical devices found.");
    }

    VkPhysicalDevice physDevice = nullptr;
    char pciName[16];

    for (uint32_t i = 0; i < physDeviceNum; i++) {
      VkPhysicalDeviceProperties deviceProperties;
      vkGetPhysicalDeviceProperties(physDevices[i], &deviceProperties);
      if (VSetup::physical_device_extension_support_drm(physDevices[i])) {
        println("setting up on {}", deviceProperties.deviceName);

        VkPhysicalDevicePCIBusInfoPropertiesEXT pci_props = {
            .sType =
                VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PCI_BUS_INFO_PROPERTIES_EXT,
        };
        VkPhysicalDeviceProperties2KHR props = {
            .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2_KHR,
            .pNext = &pci_props,
        };
        vkGetPhysicalDeviceProperties2(physDevices[i], &props);
        snprintf(pciName, 16, "%04X:%02X:%02X.%01X", pci_props.pciDomain,
                 pci_props.pciBus, pci_props.pciDevice, pci_props.pciFunction);
        physDevice = physDevices[i];
        break;
      };
    }

    if (!physDevice) {
      println("No DRM-capable Vulkan devices found.");
    }

    mDRMWindowRS = new_drm_window(pciName, 0, 0);

    // Get display property
    uint32_t displayPropertyCount = 0;
    vkGetPhysicalDeviceDisplayPropertiesKHR(physDevice, &displayPropertyCount,
                                            NULL);
    VkDisplayPropertiesKHR *pDisplayProperties =
        new VkDisplayPropertiesKHR[displayPropertyCount];
    vkGetPhysicalDeviceDisplayPropertiesKHR(physDevice, &displayPropertyCount,
                                            pDisplayProperties);

    println("displayPropertyCount: {}", displayPropertyCount);

    // Get plane property
    uint32_t planePropertyCount;
    vkGetPhysicalDeviceDisplayPlanePropertiesKHR(physDevice,
                                                 &planePropertyCount, NULL);
    VkDisplayPlanePropertiesKHR *pPlaneProperties =
        new VkDisplayPlanePropertiesKHR[planePropertyCount];
    vkGetPhysicalDeviceDisplayPlanePropertiesKHR(
        physDevice, &planePropertyCount, pPlaneProperties);

    println("planePropertyCount: {}", planePropertyCount);

    VkDisplayKHR display = VK_NULL_HANDLE;
    VkDisplayModeKHR displayMode;
    VkDisplayModePropertiesKHR *pModeProperties;
    bool foundMode = false;

    for (uint32_t i = 0; i < displayPropertyCount; ++i) {
      display = pDisplayProperties[i].display;
      uint32_t modeCount;
      vkGetDisplayModePropertiesKHR(physDevice, display, &modeCount, NULL);
      pModeProperties = new VkDisplayModePropertiesKHR[modeCount];
      vkGetDisplayModePropertiesKHR(physDevice, display, &modeCount,
                                    pModeProperties);

      for (uint32_t j = 0; j < modeCount; ++j) {
        const VkDisplayModePropertiesKHR *mode = &pModeProperties[j];

        if (mode->parameters.visibleRegion.width == this->width() &&
            mode->parameters.visibleRegion.height == this->height()) {
          displayMode = mode->displayMode;
          foundMode = true;
          break;
        }
      }
      if (foundMode) {
        break;
      }
      delete[] pModeProperties;
    }

    if (!foundMode) {
      panic("Can't find a display and a display mode!");
    }

    // Search for a best plane we can use
    uint32_t bestPlaneIndex = UINT32_MAX;
    VkDisplayKHR *pDisplays = NULL;
    for (uint32_t i = 0; i < planePropertyCount; i++) {
      uint32_t planeIndex = i;
      uint32_t displayCount;
      vkGetDisplayPlaneSupportedDisplaysKHR(physDevice, planeIndex,
                                            &displayCount, NULL);
      if (pDisplays) {
        delete[] pDisplays;
      }
      pDisplays = new VkDisplayKHR[displayCount];
      vkGetDisplayPlaneSupportedDisplaysKHR(physDevice, planeIndex,
                                            &displayCount, pDisplays);

      // Find a display that matches the current plane
      bestPlaneIndex = UINT32_MAX;
      for (uint32_t j = 0; j < displayCount; j++) {
        if (display == pDisplays[j]) {
          bestPlaneIndex = i;
          break;
        }
      }
      if (bestPlaneIndex != UINT32_MAX) {
        break;
      }
    }

    if (bestPlaneIndex == UINT32_MAX) {
      panic("Can't find a plane for displaying!");
    }

    VkDisplayPlaneCapabilitiesKHR planeCap;
    vkGetDisplayPlaneCapabilitiesKHR(physDevice, displayMode, bestPlaneIndex,
                                     &planeCap);
    VkDisplayPlaneAlphaFlagBitsKHR alphaMode =
        (VkDisplayPlaneAlphaFlagBitsKHR)0;

    if (planeCap.supportedAlpha &
        VK_DISPLAY_PLANE_ALPHA_PER_PIXEL_PREMULTIPLIED_BIT_KHR) {
      alphaMode = VK_DISPLAY_PLANE_ALPHA_PER_PIXEL_PREMULTIPLIED_BIT_KHR;
    } else if (planeCap.supportedAlpha &
               VK_DISPLAY_PLANE_ALPHA_PER_PIXEL_BIT_KHR) {
      alphaMode = VK_DISPLAY_PLANE_ALPHA_PER_PIXEL_BIT_KHR;
    } else if (planeCap.supportedAlpha &
               VK_DISPLAY_PLANE_ALPHA_GLOBAL_BIT_KHR) {
      alphaMode = VK_DISPLAY_PLANE_ALPHA_GLOBAL_BIT_KHR;
    } else if (planeCap.supportedAlpha &
               VK_DISPLAY_PLANE_ALPHA_OPAQUE_BIT_KHR) {
      alphaMode = VK_DISPLAY_PLANE_ALPHA_OPAQUE_BIT_KHR;
    }

    VkDisplaySurfaceCreateInfoKHR surfaceInfo{};
    surfaceInfo.sType = VK_STRUCTURE_TYPE_DISPLAY_SURFACE_CREATE_INFO_KHR;
    surfaceInfo.pNext = NULL;
    surfaceInfo.flags = 0;
    surfaceInfo.displayMode = displayMode;
    surfaceInfo.planeIndex = bestPlaneIndex;
    surfaceInfo.planeStackIndex =
        pPlaneProperties[bestPlaneIndex].currentStackIndex;
    surfaceInfo.transform = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR;
    surfaceInfo.globalAlpha = 1.0;
    surfaceInfo.alphaMode = alphaMode;
    surfaceInfo.imageExtent.width = this->width();
    surfaceInfo.imageExtent.height = this->height();

    vkCreateDisplayPlaneSurfaceKHR(inst, &surfaceInfo, NULL, &mVKSurface);

    auto r = new VulkanRenderer(this);
    r->init(idx);

    return r;
  };
  vkInstanceHolder vk_instance_holder() override { return mVkInstanceHolder; };
  VkInstance vk_instance() override {
    return instance_holder_get_instance(this->mVkInstanceHolder);
  };
  VkSurfaceKHR vk_surface() override { return mVKSurface; };

  void prepare() override { mDispatchTable.prepare(mDRMWindowRS); };
  void finish() override {
    mDispatchTable.wait_vblank(mDRMWindowRS);

    // mDispatchTable.set_crtc(mDRMWindowRS);
  };
  int width() override { return mDispatchTable.width(mDRMWindowRS); };
  int height() override { return mDispatchTable.height(mDRMWindowRS); };
  bool should_close() override {
    return mDispatchTable.should_close(mDRMWindowRS);
  };
  bool is_fullscreen() override {
    return mDispatchTable.is_fullscreen(mDRMWindowRS);
  };
  void toggle_fullscreen() override {
    return mDispatchTable.toggle_fullscreen(mDRMWindowRS);
  };
  Vec2 get_mouse_position() override {
    float x, y;
    mDispatchTable.get_mouse_position(mDRMWindowRS, &x, &y);
    return Vec2(x, y);
  };
  Vec2 get_mouse_delta() override {
    float x, y;
    mDispatchTable.get_mouse_delta(mDRMWindowRS, &x, &y);
    return Vec2(x, y);
  };
  Vec2 get_mouse_wheel_move() override {
    float x, y;
    mDispatchTable.get_mouse_wheel_move(mDRMWindowRS, &x, &y);
    return Vec2(x, y);
  };

  WindowFlags flags() override { return mFlags; };
  void set_flags(WindowFlags flags) override { mFlags = flags; };

  bool is_hidden() override { return false; };
  bool is_minimized() override { return false; };
  bool is_maximized() override { return true; };
  bool is_focused() override { return true; };
  void toggle_borderless_windowed() override {};
  void maximize() override {};
  void minimize() override {};
  void restore() override {};
  void set_window_icon(Image image) override {};
  void set_window_title(std::string title) override {};
  void set_window_min_size(int width, int height) override {};
  void set_window_max_size(int width, int height) override {};
  void set_window_size(int width, int height) override {};
  Vec2 position() override { return Vec2(0, 0); };
  void set_position(Vec2 pos) override {};
  std::vector<uint8_t> get_clipboard_contents() override {
    return std::vector<uint8_t>();
  };
  std::string get_key_name(KeyboardKey key) override { return ""; };
  void set_mouse_cursor(MouseCursor cursor) override {};

  void take_screenshot(std::string fileName) override {};
  void open_url(std::string url) override {};
};
