#include <cstddef>
extern "C" void iljs_getObject(const char *name);
// extern "C" void iljs_objectExec(const char *name);

class JSObject {
  void *mPtr;

public:
  JSObject(const char *name) : mPtr(NULL) {};
  inline void exec(const char *name) {}
};
