#include "glad_types.h"

//
// extern "C" __attribute__((import_module("env"), import_name(#name)))
#define GL_IMPORT(name)
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#define GLFUNC(Name, Ret, Params)                                              \
  __attribute__((import_module("env"),                                         \
                 import_name("gl" #Name))) Ret gl##Name Params;

#define GL_FUNCTIONS(X)                                                        \
  /* WebGL1 carry-overs */                                                     \
  X(ActiveTexture, void, (GLenum texture))                                     \
  X(AttachShader, void, (JSObject program, JSObject shader))                   \
  X(BindAttribLocation, void,                                                  \
    (JSObject program, GLuint index, const GLchar *name))                      \
  X(BindBuffer, void, (GLenum target, JSObject buffer))                        \
  X(BindFramebuffer, void, (GLenum target, JSObject framebuffer))              \
  X(BindRenderbuffer, void, (GLenum target, JSObject renderbuffer))            \
  X(BindTexture, void, (GLenum target, JSObject texture))                      \
  X(BlendColor, void,                                                          \
    (GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha))                 \
  X(BlendEquation, void, (GLenum mode))                                        \
  X(BlendEquationSeparate, void, (GLenum modeRGB, GLenum modeAlpha))           \
  X(BlendFunc, void, (GLenum sfactor, GLenum dfactor))                         \
  X(BlendFuncSeparate, void,                                                   \
    (GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha))          \
  X(BufferData, void,                                                          \
    (GLenum target, GLsizeiptr size, const void *data, GLenum usage))          \
  X(BufferSubData, void,                                                       \
    (GLenum target, GLintptr offset, GLsizeiptr size, const void *data))       \
  X(CheckFramebufferStatus, GLenum, (GLenum target))                           \
  X(Clear, void, (GLbitfield mask))                                            \
  X(ClearColor, void,                                                          \
    (GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha))                 \
  X(ClearDepth, void, (GLclampf depth))                                        \
  X(ClearStencil, void, (GLint s))                                             \
  X(ColorMask, void,                                                           \
    (GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha))         \
  X(CompileShader, void, (JSObject shader))                                    \
  X(CompressedTexImage2D, void,                                                \
    (GLenum target, GLint level, GLenum internalformat, GLsizei width,         \
     GLsizei height, GLint border, GLsizei imageSize, const void *data))       \
  X(CompressedTexSubImage2D, void,                                             \
    (GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width,  \
     GLsizei height, GLenum format, GLsizei imageSize, const void *data))      \
  X(CopyTexImage2D, void,                                                      \
    (GLenum target, GLint level, GLenum internalformat, GLint x, GLint y,      \
     GLsizei width, GLsizei height, GLint border))                             \
  X(CopyTexSubImage2D, void,                                                   \
    (GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint x,        \
     GLint y, GLsizei width, GLsizei height))                                  \
  X(CreateBuffer, JSObject, (void))                                            \
  X(CreateFramebuffer, JSObject, (void))                                       \
  X(CreateProgram, JSObject, (void))                                           \
  X(CreateRenderbuffer, JSObject, (void))                                      \
  X(CreateShader, JSObject, (GLenum type))                                     \
  X(CreateTexture, JSObject, (void))                                           \
  X(CullFace, void, (GLenum mode))                                             \
  X(DeleteBuffer, void, (JSObject buffer))                                     \
  X(DeleteFramebuffer, void, (JSObject framebuffer))                           \
  X(DeleteProgram, void, (JSObject program))                                   \
  X(DeleteRenderbuffer, void, (JSObject renderbuffer))                         \
  X(DeleteShader, void, (JSObject shader))                                     \
  X(DeleteTexture, void, (JSObject texture))                                   \
  X(DepthFunc, void, (GLenum func))                                            \
  X(DepthMask, void, (GLboolean flag))                                         \
  X(DepthRange, void, (GLclampf zNear, GLclampf zFar))                         \
  X(DetachShader, void, (JSObject program, JSObject shader))                   \
  X(Disable, void, (GLenum cap))                                               \
  X(DisableVertexAttribArray, void, (GLuint index))                            \
  X(DrawArrays, void, (GLenum mode, GLint first, GLsizei count))               \
  X(DrawElements, void,                                                        \
    (GLenum mode, GLsizei count, GLenum type, GLintptr offset))                \
  X(Enable, void, (GLenum cap))                                                \
  X(EnableVertexAttribArray, void, (GLuint index))                             \
  X(Finish, void, (void))                                                      \
  X(Flush, void, (void))                                                       \
  X(FramebufferRenderbuffer, void,                                             \
    (GLenum target, GLenum attachment, GLenum renderbuffertarget,              \
     JSObject renderbuffer))                                                   \
  X(FramebufferTexture2D, void,                                                \
    (GLenum target, GLenum attachment, GLenum textarget, JSObject texture,     \
     GLint level))                                                             \
  X(FrontFace, void, (GLenum mode))                                            \
  X(GenerateMipmap, void, (GLenum target))                                     \
  X(GetActiveAttrib, void,                                                     \
    (JSObject program, GLuint index, GLsizei bufSize, GLsizei * length,        \
     GLint * size, GLenum * type, GLchar * name))                              \
  X(GetActiveUniform, void,                                                    \
    (JSObject program, GLuint index, GLsizei bufSize, GLsizei * length,        \
     GLint * size, GLenum * type, GLchar * name))                              \
  X(GetAttachedShaders, void,                                                  \
    (JSObject program, GLsizei maxCount, GLsizei * count, JSObject * shaders)) \
  X(GetAttribLocation, GLint, (JSObject program, const GLchar *name))          \
  X(GetBufferParameter, void, (GLenum target, GLenum pname, GLint * params))   \
  X(GetError, GLenum, (void))                                                  \
  X(GetExtension, JSObject, (const GLchar *name))                              \
  X(GetFramebufferAttachmentParameter, void,                                   \
    (GLenum target, GLenum attachment, GLenum pname, GLint * params))          \
  X(GetParameter, void, (GLenum pname, void *data))                            \
  X(GetProgramInfoLog, void,                                                   \
    (JSObject program, GLsizei bufSize, GLsizei * length, GLchar * infoLog))   \
  X(GetProgramParameter, void,                                                 \
    (JSObject program, GLenum pname, GLint * params))                          \
  X(GetRenderbufferParameter, void,                                            \
    (GLenum target, GLenum pname, GLint * params))                             \
  X(GetShaderInfoLog, void,                                                    \
    (JSObject shader, GLsizei bufSize, GLsizei * length, GLchar * infoLog))    \
  X(GetShaderParameter, void, (JSObject shader, GLenum pname, GLint * params)) \
  X(GetShaderPrecisionFormat, void,                                            \
    (GLenum shadertype, GLenum precisiontype, GLint * range,                   \
     GLint * precision))                                                       \
  X(GetShaderSource, void,                                                     \
    (JSObject shader, GLsizei bufSize, GLsizei * length, GLchar * source))     \
  X(GetSupportedExtensions, JSObject, (void))                                  \
  X(GetTexParameter, void, (GLenum target, GLenum pname, GLint * params))      \
  X(GetUniform, void, (JSObject program, JSObject location, void *params))     \
  X(GetUniformLocation, JSObject, (JSObject program, const GLchar *name))      \
  X(GetVertexAttrib, void, (GLuint index, GLenum pname, void *params))         \
  X(GetVertexAttribOffset, GLsizeiptr, (GLuint index, GLenum pname))           \
  X(Hint, void, (GLenum target, GLenum mode))                                  \
  X(IsBuffer, GLboolean, (JSObject buffer))                                    \
  X(IsEnabled, GLboolean, (GLenum cap))                                        \
  X(IsFramebuffer, GLboolean, (JSObject framebuffer))                          \
  X(IsProgram, GLboolean, (JSObject program))                                  \
  X(IsRenderbuffer, GLboolean, (JSObject renderbuffer))                        \
  X(IsShader, GLboolean, (JSObject shader))                                    \
  X(IsTexture, GLboolean, (JSObject texture))                                  \
  X(LineWidth, void, (GLfloat width))                                          \
  X(LinkProgram, void, (JSObject program))                                     \
  X(PixelStorei, void, (GLenum pname, GLint param))                            \
  X(PolygonOffset, void, (GLfloat factor, GLfloat units))                      \
  X(ReadPixels, void,                                                          \
    (GLint x, GLint y, GLsizei width, GLsizei height, GLenum format,           \
     GLenum type, void *pixels))                                               \
  X(RenderbufferStorage, void,                                                 \
    (GLenum target, GLenum internalformat, GLsizei width, GLsizei height))     \
  X(SampleCoverage, void, (GLfloat value, GLboolean invert))                   \
  X(Scissor, void, (GLint x, GLint y, GLsizei width, GLsizei height))          \
  X(ShaderSource, void, (JSObject shader, const GLchar *source))               \
  X(StencilFunc, void, (GLenum func, GLint ref, GLuint mask))                  \
  X(StencilFuncSeparate, void,                                                 \
    (GLenum face, GLenum func, GLint ref, GLuint mask))                        \
  X(StencilMask, void, (GLuint mask))                                          \
  X(StencilMaskSeparate, void, (GLenum face, GLuint mask))                     \
  X(StencilOp, void, (GLenum fail, GLenum zfail, GLenum zpass))                \
  X(StencilOpSeparate, void,                                                   \
    (GLenum face, GLenum sfail, GLenum dpfail, GLenum dppass))                 \
  X(TexImage2D, void,                                                          \
    (GLenum target, GLint level, GLint internalformat, GLsizei width,          \
     GLsizei height, GLint border, GLenum format, GLenum type,                 \
     const void *pixels))                                                      \
  X(TexParameterf, void, (GLenum target, GLenum pname, GLfloat param))         \
  X(TexParameteri, void, (GLenum target, GLenum pname, GLint param))           \
  X(TexSubImage2D, void,                                                       \
    (GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width,  \
     GLsizei height, GLenum format, GLenum type, const void *pixels))          \
  X(Uniform1f, void, (JSObject location, GLfloat v0))                          \
  X(Uniform1fv, void,                                                          \
    (JSObject location, GLsizei count, const GLfloat *value))                  \
  X(Uniform1i, void, (JSObject location, GLint v0))                            \
  X(Uniform1iv, void, (JSObject location, GLsizei count, const GLint *value))  \
  X(Uniform2f, void, (JSObject location, GLfloat v0, GLfloat v1))              \
  X(Uniform2fv, void,                                                          \
    (JSObject location, GLsizei count, const GLfloat *value))                  \
  X(Uniform2i, void, (JSObject location, GLint v0, GLint v1))                  \
  X(Uniform2iv, void, (JSObject location, GLsizei count, const GLint *value))  \
  X(Uniform3f, void, (JSObject location, GLfloat v0, GLfloat v1, GLfloat v2))  \
  X(Uniform3fv, void,                                                          \
    (JSObject location, GLsizei count, const GLfloat *value))                  \
  X(Uniform3i, void, (JSObject location, GLint v0, GLint v1, GLint v2))        \
  X(Uniform3iv, void, (JSObject location, GLsizei count, const GLint *value))  \
  X(Uniform4f, void,                                                           \
    (JSObject location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3))       \
  X(Uniform4fv, void,                                                          \
    (JSObject location, GLsizei count, const GLfloat *value))                  \
  X(Uniform4i, void,                                                           \
    (JSObject location, GLint v0, GLint v1, GLint v2, GLint v3))               \
  X(Uniform4iv, void, (JSObject location, GLsizei count, const GLint *value))  \
  X(UniformMatrix2fv, void,                                                    \
    (JSObject location, GLsizei count, GLboolean transpose,                    \
     const GLfloat *value))                                                    \
  X(UniformMatrix3fv, void,                                                    \
    (JSObject location, GLsizei count, GLboolean transpose,                    \
     const GLfloat *value))                                                    \
  X(UniformMatrix4fv, void,                                                    \
    (JSObject location, GLsizei count, GLboolean transpose,                    \
     const GLfloat *value))                                                    \
  X(UseProgram, void, (JSObject program))                                      \
  X(ValidateProgram, void, (JSObject program))                                 \
  X(VertexAttrib1f, void, (GLuint index, GLfloat x))                           \
  X(VertexAttrib1fv, void, (GLuint index, const GLfloat *v))                   \
  X(VertexAttrib2f, void, (GLuint index, GLfloat x, GLfloat y))                \
  X(VertexAttrib2fv, void, (GLuint index, const GLfloat *v))                   \
  X(VertexAttrib3f, void, (GLuint index, GLfloat x, GLfloat y, GLfloat z))     \
  X(VertexAttrib3fv, void, (GLuint index, const GLfloat *v))                   \
  X(VertexAttrib4f, void,                                                      \
    (GLuint index, GLfloat x, GLfloat y, GLfloat z, GLfloat w))                \
  X(VertexAttrib4fv, void, (GLuint index, const GLfloat *v))                   \
  X(VertexAttribPointer, void,                                                 \
    (GLuint index, GLint size, GLenum type, GLboolean normalized,              \
     GLsizei stride, GLintptr offset))                                         \
  X(Viewport, void, (GLint x, GLint y, GLsizei width, GLsizei height))         \
  /* WebGL2 additions */                                                       \
  X(BeginQuery, void, (GLenum target, JSObject query))                         \
  X(BeginTransformFeedback, void, (GLenum primitiveMode))                      \
  X(BindBufferBase, void, (GLenum target, GLuint index, JSObject buffer))      \
  X(BindBufferRange, void,                                                     \
    (GLenum target, GLuint index, JSObject buffer, GLintptr offset,            \
     GLsizeiptr size))                                                         \
  X(BindSampler, void, (GLuint unit, JSObject sampler))                        \
  X(BindTransformFeedback, void, (GLenum target, JSObject tf))                 \
  X(BindVertexArray, void, (JSObject vertexArray))                             \
  X(BlitFramebuffer, void,                                                     \
    (GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1, GLint dstX0,          \
     GLint dstY0, GLint dstX1, GLint dstY1, GLbitfield mask, GLenum filter))   \
  X(ClearBufferfi, void,                                                       \
    (GLenum buffer, GLint drawbuffer, GLfloat depth, GLint stencil))           \
  X(ClearBufferfv, void,                                                       \
    (GLenum buffer, GLint drawbuffer, const GLfloat *value))                   \
  X(ClearBufferiv, void,                                                       \
    (GLenum buffer, GLint drawbuffer, const GLint *value))                     \
  X(ClearBufferuiv, void,                                                      \
    (GLenum buffer, GLint drawbuffer, const GLuint *value))                    \
  X(ClientWaitSync, GLenum,                                                    \
    (JSObject sync, GLbitfield flags, GLuint64 timeout))                       \
  X(CompressedTexImage3D, void,                                                \
    (GLenum target, GLint level, GLenum internalformat, GLsizei width,         \
     GLsizei height, GLsizei depth, GLint border, GLsizei imageSize,           \
     const void *data))                                                        \
  X(CompressedTexSubImage3D, void,                                             \
    (GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset,  \
     GLsizei width, GLsizei height, GLsizei depth, GLenum format,              \
     GLsizei imageSize, const void *data))                                     \
  X(CopyBufferSubData, void,                                                   \
    (GLenum readTarget, GLenum writeTarget, GLintptr readOffset,               \
     GLintptr writeOffset, GLsizeiptr size))                                   \
  X(CopyTexSubImage3D, void,                                                   \
    (GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset,  \
     GLint x, GLint y, GLsizei width, GLsizei height))                         \
  X(CreateQuery, JSObject, (void))                                             \
  X(CreateSampler, JSObject, (void))                                           \
  X(CreateTransformFeedback, JSObject, (void))                                 \
  X(CreateVertexArray, JSObject, (void))                                       \
  X(DeleteQuery, void, (JSObject query))                                       \
  X(DeleteSampler, void, (JSObject sampler))                                   \
  X(DeleteSync, void, (JSObject sync))                                         \
  X(DeleteTransformFeedback, void, (JSObject tf))                              \
  X(DeleteVertexArray, void, (JSObject vertexArray))                           \
  X(DrawArraysInstanced, void,                                                 \
    (GLenum mode, GLint first, GLsizei count, GLsizei instanceCount))          \
  X(DrawBuffers, void, (GLsizei n, const GLenum *bufs))                        \
  X(DrawElementsInstanced, void,                                               \
    (GLenum mode, GLsizei count, GLenum type, GLintptr offset,                 \
     GLsizei instanceCount))                                                   \
  X(DrawRangeElements, void,                                                   \
    (GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type,        \
     GLintptr offset))                                                         \
  X(EndQuery, void, (GLenum target))                                           \
  X(EndTransformFeedback, void, (void))                                        \
  X(FenceSync, JSObject, (GLenum condition, GLbitfield flags))                 \
  X(FramebufferTextureLayer, void,                                             \
    (GLenum target, GLenum attachment, JSObject texture, GLint level,          \
     GLint layer))                                                             \
  X(GetActiveUniformBlockName, void,                                           \
    (JSObject program, GLuint uniformBlockIndex, GLsizei bufSize,              \
     GLsizei * length, GLchar * uniformBlockName))                             \
  X(GetActiveUniformBlockParameter, void,                                      \
    (JSObject program, GLuint uniformBlockIndex, GLenum pname,                 \
     GLint * params))                                                          \
  X(GetActiveUniforms, void,                                                   \
    (JSObject program, GLsizei uniformCount, const GLuint *uniformIndices,     \
     GLenum pname, GLint *params))                                             \
  X(GetFragDataLocation, GLint, (JSObject program, const GLchar *name))        \
  X(GetIndexedParameter, void, (GLenum target, GLuint index, void *data))      \
  X(GetInternalformatParameter, void,                                          \
    (GLenum target, GLenum internalformat, GLenum pname, GLint * params))      \
  X(GetQueryParameter, void, (JSObject query, GLenum pname, GLint * params))   \
  X(GetQuery, void, (GLenum target, GLenum pname, GLint * params))             \
  X(GetSamplerParameter, void, (JSObject sampler, GLenum pname, void *params)) \
  X(GetSyncParameter, void, (JSObject sync, GLenum pname, GLint * params))     \
  X(GetTransformFeedbackVarying, void,                                         \
    (JSObject program, GLuint index, GLsizei bufSize, GLsizei * length,        \
     GLsizei * size, GLenum * type, GLchar * name))                            \
  X(GetUniformBlockIndex, GLuint,                                              \
    (JSObject program, const GLchar *uniformBlockName))                        \
  X(GetUniformIndices, void,                                                   \
    (JSObject program, GLsizei uniformCount,                                   \
     const GLchar *const *uniformNames, GLuint *uniformIndices))               \
  X(InvalidateFramebuffer, void,                                               \
    (GLenum target, GLsizei numAttachments, const GLenum *attachments))        \
  X(InvalidateSubFramebuffer, void,                                            \
    (GLenum target, GLsizei numAttachments, const GLenum *attachments,         \
     GLint x, GLint y, GLsizei width, GLsizei height))                         \
  X(IsQuery, GLboolean, (JSObject query))                                      \
  X(IsSampler, GLboolean, (JSObject sampler))                                  \
  X(IsSync, GLboolean, (JSObject sync))                                        \
  X(IsTransformFeedback, GLboolean, (JSObject tf))                             \
  X(IsVertexArray, GLboolean, (JSObject vertexArray))                          \
  X(PauseTransformFeedback, void, (void))                                      \
  X(ReadBuffer, void, (GLenum src))                                            \
  X(RenderbufferStorageMultisample, void,                                      \
    (GLenum target, GLsizei samples, GLenum internalformat, GLsizei width,     \
     GLsizei height))                                                          \
  X(ResumeTransformFeedback, void, (void))                                     \
  X(SamplerParameterf, void, (JSObject sampler, GLenum pname, GLfloat param))  \
  X(SamplerParameteri, void, (JSObject sampler, GLenum pname, GLint param))    \
  X(TexImage3D, void,                                                          \
    (GLenum target, GLint level, GLint internalformat, GLsizei width,          \
     GLsizei height, GLsizei depth, GLint border, GLenum format, GLenum type,  \
     const void *pixels))                                                      \
  X(TexStorage2D, void,                                                        \
    (GLenum target, GLsizei levels, GLenum internalformat, GLsizei width,      \
     GLsizei height))                                                          \
  X(TexStorage3D, void,                                                        \
    (GLenum target, GLsizei levels, GLenum internalformat, GLsizei width,      \
     GLsizei height, GLsizei depth))                                           \
  X(TexSubImage3D, void,                                                       \
    (GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset,  \
     GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, \
     const void *pixels))                                                      \
  X(TransformFeedbackVaryings, void,                                           \
    (JSObject program, GLsizei count, const GLchar *const *varyings,           \
     GLenum bufferMode))                                                       \
  X(Uniform1ui, void, (JSObject location, GLuint v0))                          \
  X(Uniform1uiv, void,                                                         \
    (JSObject location, GLsizei count, const GLuint *value))                   \
  X(Uniform2ui, void, (JSObject location, GLuint v0, GLuint v1))               \
  X(Uniform2uiv, void,                                                         \
    (JSObject location, GLsizei count, const GLuint *value))                   \
  X(Uniform3ui, void, (JSObject location, GLuint v0, GLuint v1, GLuint v2))    \
  X(Uniform3uiv, void,                                                         \
    (JSObject location, GLsizei count, const GLuint *value))                   \
  X(Uniform4ui, void,                                                          \
    (JSObject location, GLuint v0, GLuint v1, GLuint v2, GLuint v3))           \
  X(Uniform4uiv, void,                                                         \
    (JSObject location, GLsizei count, const GLuint *value))                   \
  X(UniformBlockBinding, void,                                                 \
    (JSObject program, GLuint uniformBlockIndex, GLuint uniformBlockBinding))  \
  X(UniformMatrix2x3fv, void,                                                  \
    (JSObject location, GLsizei count, GLboolean transpose,                    \
     const GLfloat *value))                                                    \
  X(UniformMatrix2x4fv, void,                                                  \
    (JSObject location, GLsizei count, GLboolean transpose,                    \
     const GLfloat *value))                                                    \
  X(UniformMatrix3x2fv, void,                                                  \
    (JSObject location, GLsizei count, GLboolean transpose,                    \
     const GLfloat *value))                                                    \
  X(UniformMatrix3x4fv, void,                                                  \
    (JSObject location, GLsizei count, GLboolean transpose,                    \
     const GLfloat *value))                                                    \
  X(UniformMatrix4x2fv, void,                                                  \
    (JSObject location, GLsizei count, GLboolean transpose,                    \
     const GLfloat *value))                                                    \
  X(UniformMatrix4x3fv, void,                                                  \
    (JSObject location, GLsizei count, GLboolean transpose,                    \
     const GLfloat *value))                                                    \
  X(VertexAttribDivisor, void, (GLuint index, GLuint divisor))                 \
  X(VertexAttribI4i, void, (GLuint index, GLint x, GLint y, GLint z, GLint w)) \
  X(VertexAttribI4iv, void, (GLuint index, const GLint *v))                    \
  X(VertexAttribI4ui, void,                                                    \
    (GLuint index, GLuint x, GLuint y, GLuint z, GLuint w))                    \
  X(VertexAttribI4uiv, void, (GLuint index, const GLuint *v))                  \
  X(VertexAttribIPointer, void,                                                \
    (GLuint index, GLint size, GLenum type, GLsizei stride, GLintptr offset))  \
  X(WaitSync, void, (JSObject sync, GLbitfield flags, GLuint64 timeout))       \
  /* Your extras */                                                            \
  X(Constructor, JSObject, (void))                                             \
  X(DrawingBufferStorage, void,                                                \
    (GLenum format, GLsizei width, GLsizei height))                            \
  X(MakeXRCompatible, void, (void))                                            \
  X(IsContextLost, GLboolean, (void))                                          \
  X(GetContextAttributes, JSObject, (void))
GL_FUNCTIONS(GLFUNC)

#ifdef __cplusplus
} // extern "C"
#endif
