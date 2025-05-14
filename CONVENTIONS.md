## C++

**Syntax guidelines**

If something isn't listed here, it either means there's no rules or you shouldn't use it. See below.

| Code element                 | Convention | Example                                                   |
| ---------------------------- | :--------: | --------------------------------------------------------- |
| Defines                      |  ALL_CAPS  | `#define PLATFORM_DESKTOP`                                |
| Macros                       |  ALL_CAPS  | `#define MIN(a,b) (((a)<(b))?(a):(b))`                    |
| Variables                    | lowerCase  | `int screenWidth = 0;`, `float targetFrameTime = 0.016f;` |
| Local variables              | lowerCase  | `VkAttachmentReference colorAttachmentRef;`               |
| Enum Class                   | TitleCase  | `enum class TextureFormat`                                |
| Enum members                 | TitleCase  | `UncompressedR8B8G8`                                      |
| Class/struct                 | TitleCase  | `class Texture2D`, `struct Material`                      |
| Class/struct private members | mCamelCase | `VulkanRenderer mRenderer;`                               |
| Class/struct public members  | lowerCase  | `Shader shader;`                                          |
| Functions and Methods        | snake_case | `init_window()`, `load_image_from_memory()`               |
| Functions params             | lowerCase  | `width`, `height`                                         |

**Disallowed (with no elaboration):**

- Ternary Operators
- Global/static variables, unless another API absolutely forces you to use it.
- If/else brackets without braces
- `using namespace std;`

**Disallowed, or allowed but with rules/recommendations:**

- Custom templates: These are allowed if it can be defended (i.e. as a replacement for C's varargs), but 90% of the allowed use cases for them are already found in the standard library. Consider the three list classes avaliable in C++20 before you make your own.
- Template metaprogramming: For any metaprogramming, consider linking to Rust code instead for its proc macros system, or use modern C++ features such as constexpr. Do not use C++ templates for this use case.
- Inheritance/polymorphism: **Heavily** prefer abstract base classes, stray away from placing member variables in the inherited classes. If you do, do not publicly expose the fields, write getters/setters for them instead.
- Function overloading: Functions with the same name but different signature are strictly disallowed. If a function needs an optional variable, use `std::optional`.
- Operator overloading: Use it if it would make sense semantically. For instance, a Vector class can implement arithematic operators as it is based in mathematics. Do not use it in many of the ways C++'s stdlib does (i.e. `std::cout << "string" << std::endl`)
- std::cout/std::endl: Use the dedicated printing functions instead.
- Exceptions: There are no rules against this but you should either prefer the `panic` function or returning an error discretely.
- Fields: Avoid public facing fields in the internal api, use getters/setters instead.

## Rust

- Do not mark entire functions as unsafe, explictly mark unsafe operations with the unsafe block.
- Writing with `no_std` is preferred, especially if you only need the standard library for one thing and it's something you could implement yourself (and/or there are crates you could use that support no_std).
