#include "font.hpp"
#include "ioilib/utils/print.hpp"
#include <cstdlib>
#include <fstream>
#include <ioilib/types.hpp>
#include <vector>

#ifndef _WIN32
#include <filesystem>
#else
#include <windows.h>
__int64 FileSize(const char* name)
{
    HANDLE hFile = CreateFile(name, GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile==INVALID_HANDLE_VALUE)
        return -1; // error condition, could call GetLastError to find out more

    LARGE_INTEGER size;
    if (!GetFileSizeEx(hFile, &size))
    {
        CloseHandle(hFile);
        return -1; // error condition, could call GetLastError to find out more
    }

    CloseHandle(hFile);
    return size.QuadPart;
}
#endif


Font *Font::from_file(std::string path) {
  std::vector<Font *> fonts;
  Font *font = new Font();
  font->mInternel = new Font::FontInternal();

  std::ifstream f(path);

#ifndef _WIN32
  size_t s = std::filesystem::file_size(path);
#else
  size_t s = FileSize(path.c_str());
#endif

  std::vector<uint8_t> buf;
  buf.resize(s);
  f.read((char *)buf.data(), s);
  f.close();

  const char *err = fd_from_bytes(buf.data(), s, font_settings_default(),
                                  &font->mInternel->font);
  if (err != nullptr) {
    panic("ERROR LOADING {}: {}", path.c_str(), err);
  }

  return font;
}

Font::~Font() {
  ioilib_rust_type_free(mInternel->font);
  delete mInternel;
}

void Font::set_shader(Shader *shader) { mInternel->mShader = shader; }
