import {
  WASI,
  ConsoleStdout,
  PreopenDirectory,
  Directory,
  File,
} from "https://cdn.jsdelivr.net/npm/@bjorn3/browser_wasi_shim@0.4.2/dist/index.min.js";

var canvas;
var wasm;
var gl_context;
var imports = {};

const objectTable = new Map();
let nextHandle = 1; // start at 1 so 0 can mean null

function object_get(handle) {
  return objectTable.get(handle) ?? null;
}

function object_store(obj) {
  if (obj === undefined || obj === null) return 0;
  const handle = nextHandle++;
  objectTable.set(handle, obj);
  return handle;
}

function get_cstring(memory, ptr) {
  const bytes = new Uint8Array(memory.buffer);
  let end = ptr;
  while (bytes[end] !== 0) end++;
  return new TextDecoder().decode(bytes.subarray(ptr, end));
}

function iljs_window_setup(name, width, height) {
  document.title = get_cstring(wasm.instance.exports.memory, name);
  canvas.style.width = width + "px";
  canvas.style.height = height + "px";

  gl_context.clearColor(0.0, 0.0, 0.0, 1.0);
  gl_context.clear(gl_context.COLOR_BUFFER_BIT);
}

function gl_populate(env) {
  env.glActiveTexture = (texture) => gl_context.activeTexture(texture);
  env.glAttachShader = (program, shader) =>
    gl_context.attachShader(object_get(program), object_get(shader));
  env.glBindAttribLocation = (program, index, name) =>
    gl_context.bindAttribLocation(
      object_get(program),
      index,
      get_cstring(wasm.instance.exports.memory, name),
    );
  env.glBindBuffer = (target, buffer) =>
    gl_context.bindBuffer(target, object_get(buffer));
  env.glBindFramebuffer = (target, fb) =>
    gl_context.bindFramebuffer(target, object_get(fb));
  env.glBindRenderbuffer = (target, rb) =>
    gl_context.bindRenderbuffer(target, object_get(rb));
  env.glBindTexture = (target, tex) =>
    gl_context.bindTexture(target, object_get(tex));
  env.glBlendColor = (r, g, b, a) => gl_context.blendColor(r, g, b, a);
  env.glBlendEquation = (mode) => gl_context.blendEquation(mode);
  env.glBlendEquationSeparate = (modeRGB, modeAlpha) =>
    gl_context.blendEquationSeparate(modeRGB, modeAlpha);
  env.glBlendFunc = (sfactor, dfactor) =>
    gl_context.blendFunc(sfactor, dfactor);
  env.glBlendFuncSeparate = (srcRGB, dstRGB, srcAlpha, dstAlpha) =>
    gl_context.blendFuncSeparate(srcRGB, dstRGB, srcAlpha, dstAlpha);
  env.glBufferData = (target, size, data, usage) =>
    gl_context.bufferData(
      target,
      new Uint8Array(wasm.instance.exports.memory.buffer, data, size),
      usage,
    );
  env.glBufferSubData = (target, offset, size, data) =>
    gl_context.bufferSubData(
      target,
      offset,
      new Uint8Array(wasm.instance.exports.memory.buffer, data, size),
    );
  env.glCheckFramebufferStatus = (target) =>
    gl_context.checkFramebufferStatus(target);
  env.glClear = (mask) => gl_context.clear(mask);
  env.glClearColor = (r, g, b, a) => gl_context.clearColor(r, g, b, a);
  env.glClearDepth = (depth) => gl_context.clearDepth(depth);
  env.glClearStencil = (s) => gl_context.clearStencil(s);
  env.glColorMask = (r, g, b, a) => gl_context.colorMask(!!r, !!g, !!b, !!a);
  env.glCompileShader = (shader) =>
    gl_context.compileShader(object_get(shader));
  env.glCompressedTexImage2D = (target, level, fmt, w, h, border, size, data) =>
    gl_context.compressedTexImage2D(
      target,
      level,
      fmt,
      w,
      h,
      border,
      new Uint8Array(wasm.instance.exports.memory.buffer, data, size),
    );
  env.glCompressedTexSubImage2D = (
    target,
    level,
    x,
    y,
    w,
    h,
    fmt,
    size,
    data,
  ) =>
    gl_context.compressedTexSubImage2D(
      target,
      level,
      x,
      y,
      w,
      h,
      fmt,
      new Uint8Array(wasm.instance.exports.memory.buffer, data, size),
    );
  env.glCopyTexImage2D = (target, level, fmt, x, y, w, h, border) =>
    gl_context.copyTexImage2D(target, level, fmt, x, y, w, h, border);
  env.glCopyTexSubImage2D = (target, level, xoff, yoff, x, y, w, h) =>
    gl_context.copyTexSubImage2D(target, level, xoff, yoff, x, y, w, h);
  env.glCreateBuffer = () => object_store(gl_context.createBuffer());
  env.glCreateFramebuffer = () => object_store(gl_context.createFramebuffer());
  env.glCreateProgram = () => object_store(gl_context.createProgram());
  env.glCreateRenderbuffer = () =>
    object_store(gl_context.createRenderbuffer());
  env.glCreateShader = (type) => object_store(gl_context.createShader(type));
  env.glCreateTexture = () => object_store(gl_context.createTexture());
  env.glCullFace = (mode) => gl_context.cullFace(mode);
  env.glDeleteBuffer = (buf) => gl_context.deleteBuffer(object_get(buf));
  env.glDeleteFramebuffer = (fb) =>
    gl_context.deleteFramebuffer(object_get(fb));
  env.glDeleteProgram = (prog) => gl_context.deleteProgram(object_get(prog));
  env.glDeleteRenderbuffer = (rb) =>
    gl_context.deleteRenderbuffer(object_get(rb));
  env.glDeleteShader = (shader) => gl_context.deleteShader(object_get(shader));
  env.glDeleteTexture = (tex) => gl_context.deleteTexture(object_get(tex));
  env.glDepthFunc = (func) => gl_context.depthFunc(func);
  env.glDepthMask = (flag) => gl_context.depthMask(!!flag);
  env.glDepthRange = (near, far) => gl_context.depthRange(near, far);
  env.glDetachShader = (program, shader) =>
    gl_context.detachShader(object_get(program), object_get(shader));
  env.glDisable = (cap) => gl_context.disable(cap);
  env.glDisableVertexAttribArray = (index) =>
    gl_context.disableVertexAttribArray(index);
  env.glDrawArrays = (mode, first, count) =>
    gl_context.drawArrays(mode, first, count);
  env.glDrawElements = (mode, count, type, offset) =>
    gl_context.drawElements(mode, count, type, offset);
  env.glEnable = (cap) => gl_context.enable(cap);
  env.glEnableVertexAttribArray = (index) =>
    gl_context.enableVertexAttribArray(index);
  env.glFinish = () => gl_context.finish();
  env.glFlush = () => gl_context.flush();
  env.glFramebufferRenderbuffer = (target, attachment, rbtarget, rb) =>
    gl_context.framebufferRenderbuffer(
      target,
      attachment,
      rbtarget,
      object_get(rb),
    );
  env.glFramebufferTexture2D = (target, attachment, textarget, tex, level) =>
    gl_context.framebufferTexture2D(
      target,
      attachment,
      textarget,
      object_get(tex),
      level,
    );
  env.glFrontFace = (mode) => gl_context.frontFace(mode);
  env.glGenerateMipmap = (target) => gl_context.generateMipmap(target);
  env.glGetAttribLocation = (program, name) =>
    gl_context.getAttribLocation(
      object_get(program),
      get_cstring(wasm.instance.exports.memory, name),
    );
  env.glGetError = () => gl_context.getError();
  env.glGetExtension = (name) =>
    object_store(
      gl_context.getExtension(get_cstring(wasm.instance.exports.memory, name)),
    );
  ((env.glGetProgramInfoLog = (program, bufSize, lengthPtr, infoLog) => {
    const log = gl_context.getProgramInfoLog(object_get(program)) ?? "";
    const bytes = new TextEncoder().encode(log.substring(0, bufSize - 1));
    new Uint8Array(
      wasm.instance.exports.memory.buffer,
      infoLog,
      bytes.length + 1,
    ).set([...bytes, 0]);
    if (lengthPtr)
      new Int32Array(wasm.instance.exports.memory.buffer, lengthPtr, 1)[0] =
        bytes.length;
  }),
    (env.glGetShaderInfoLog = (shader, bufSize, lengthPtr, infoLog) => {
      const log = gl_context.getShaderInfoLog(object_get(shader)) ?? "";
      const bytes = new TextEncoder().encode(log.substring(0, bufSize - 1));
      new Uint8Array(
        wasm.instance.exports.memory.buffer,
        infoLog,
        bytes.length + 1,
      ).set([...bytes, 0]);
      if (lengthPtr)
        new Int32Array(wasm.instance.exports.memory.buffer, lengthPtr, 1)[0] =
          bytes.length;
    }),
    (env.glGetShaderPrecisionFormat = (
      shaderType,
      precType,
      rangePtr,
      precPtr,
    ) => {
      const fmt = gl_context.getShaderPrecisionFormat(shaderType, precType);
      if (rangePtr) {
        const v = new Int32Array(
          wasm.instance.exports.memory.buffer,
          rangePtr,
          2,
        );
        v[0] = fmt.rangeMin;
        v[1] = fmt.rangeMax;
      }
      if (precPtr)
        new Int32Array(wasm.instance.exports.memory.buffer, precPtr, 1)[0] =
          fmt.precision;
    }),
    (env.glGetUniformLocation = (program, name) =>
      object_store(
        gl_context.getUniformLocation(
          object_get(program),
          get_cstring(wasm.instance.exports.memory, name),
        ),
      )));
  env.glHint = (target, mode) => gl_context.hint(target, mode);
  ((env.glIsBuffer = (buf) =>
    env.gl_context.isBuffer(object_get(buf)) ? 1 : 0),
    (env.glIsEnabled = (cap) => (env.gl_context.isEnabled(cap) ? 1 : 0)));
  ((env.glIsFramebuffer = (fb) =>
    env.gl_context.isFramebuffer(object_get(fb)) ? 1 : 0),
    (env.glIsProgram = (prog) =>
      env.gl_context.isProgram(object_get(prog)) ? 1 : 0),
    (env.glIsRenderbuffer = (rb) =>
      env.gl_context.isRenderbuffer(object_get(rb)) ? 1 : 0),
    (env.glIsShader = (shader) =>
      env.gl_context.isShader(object_get(shader)) ? 1 : 0),
    (env.glIsTexture = (tex) =>
      env.gl_context.isTexture(object_get(tex)) ? 1 : 0),
    (env.glLineWidth = (width) => gl_context.lineWidth(width)));
  env.glLinkProgram = (program) => gl_context.linkProgram(object_get(program));
  env.glPixelStorei = (pname, param) => gl_context.pixelStorei(pname, param);
  env.glPolygonOffset = (factor, units) =>
    gl_context.polygonOffset(factor, units);
  env.glReadPixels = (x, y, w, h, fmt, type, pixels) =>
    gl_context.readPixels(
      x,
      y,
      w,
      h,
      fmt,
      type,
      new Uint8Array(wasm.instance.exports.memory.buffer, pixels),
    );
  env.glRenderbufferStorage = (target, fmt, w, h) =>
    gl_context.renderbufferStorage(target, fmt, w, h);
  env.glSampleCoverage = (value, invert) =>
    gl_context.sampleCoverage(value, !!invert);
  env.glScissor = (x, y, w, h) => gl_context.scissor(x, y, w, h);
  env.glShaderSource = (shader, src) =>
    gl_context.shaderSource(
      object_get(shader),
      get_cstring(wasm.instance.exports.memory, src),
    );
  env.glStencilFunc = (func, ref, mask) =>
    gl_context.stencilFunc(func, ref, mask);
  env.glStencilFuncSeparate = (face, func, ref, mask) =>
    gl_context.stencilFuncSeparate(face, func, ref, mask);
  env.glStencilMask = (mask) => gl_context.stencilMask(mask);
  env.glStencilMaskSeparate = (face, mask) =>
    gl_context.stencilMaskSeparate(face, mask);
  env.glStencilOp = (fail, zfail, zpass) =>
    gl_context.stencilOp(fail, zfail, zpass);
  env.glStencilOpSeparate = (face, sfail, dpfail, dppass) =>
    gl_context.stencilOpSeparate(face, sfail, dpfail, dppass);
  env.glTexImage2D = (target, level, ifmt, w, h, border, fmt, type, pixels) =>
    gl_context.texImage2D(
      target,
      level,
      ifmt,
      w,
      h,
      border,
      fmt,
      type,
      pixels
        ? new Uint8Array(wasm.instance.exports.memory.buffer, pixels)
        : null,
    );
  env.glTexParameterf = (target, pname, param) =>
    gl_context.texParameterf(target, pname, param);
  env.glTexParameteri = (target, pname, param) =>
    gl_context.texParameteri(target, pname, param);
  env.glTexSubImage2D = (target, level, x, y, w, h, fmt, type, pixels) =>
    gl_context.texSubImage2D(
      target,
      level,
      x,
      y,
      w,
      h,
      fmt,
      type,
      new Uint8Array(wasm.instance.exports.memory.buffer, pixels),
    );
  env.glUniform1f = (loc, v0) => gl_context.uniform1f(object_get(loc), v0);
  env.glUniform1fv = (loc, count, ptr) =>
    gl_context.uniform1fv(
      object_get(loc),
      new Float32Array(wasm.instance.exports.memory.buffer, ptr, count),
    );
  env.glUniform1i = (loc, v0) => gl_context.uniform1i(object_get(loc), v0);
  env.glUniform1iv = (loc, count, ptr) =>
    gl_context.uniform1iv(
      object_get(loc),
      new Int32Array(wasm.instance.exports.memory.buffer, ptr, count),
    );
  env.glUniform2f = (loc, v0, v1) =>
    gl_context.uniform2f(object_get(loc), v0, v1);
  env.glUniform2fv = (loc, count, ptr) =>
    gl_context.uniform2fv(
      object_get(loc),
      new Float32Array(wasm.instance.exports.memory.buffer, ptr, count * 2),
    );
  env.glUniform2i = (loc, v0, v1) =>
    gl_context.uniform2i(object_get(loc), v0, v1);
  env.glUniform2iv = (loc, count, ptr) =>
    gl_context.uniform2iv(
      object_get(loc),
      new Int32Array(wasm.instance.exports.memory.buffer, ptr, count * 2),
    );
  env.glUniform3f = (loc, v0, v1, v2) =>
    gl_context.uniform3f(object_get(loc), v0, v1, v2);
  env.glUniform3fv = (loc, count, ptr) =>
    gl_context.uniform3fv(
      object_get(loc),
      new Float32Array(wasm.instance.exports.memory.buffer, ptr, count * 3),
    );
  env.glUniform3i = (loc, v0, v1, v2) =>
    gl_context.uniform3i(object_get(loc), v0, v1, v2);
  env.glUniform3iv = (loc, count, ptr) =>
    gl_context.uniform3iv(
      object_get(loc),
      new Int32Array(wasm.instance.exports.memory.buffer, ptr, count * 3),
    );
  env.glUniform4f = (loc, v0, v1, v2, v3) =>
    gl_context.uniform4f(object_get(loc), v0, v1, v2, v3);
  env.glUniform4fv = (loc, count, ptr) =>
    gl_context.uniform4fv(
      object_get(loc),
      new Float32Array(wasm.instance.exports.memory.buffer, ptr, count * 4),
    );
  env.glUniform4i = (loc, v0, v1, v2, v3) =>
    gl_context.uniform4i(object_get(loc), v0, v1, v2, v3);
  env.glUniform4iv = (loc, count, ptr) =>
    gl_context.uniform4iv(
      object_get(loc),
      new Int32Array(wasm.instance.exports.memory.buffer, ptr, count * 4),
    );
  env.glUniformMatrix2fv = (loc, count, transpose, ptr) =>
    gl_context.uniformMatrix2fv(
      object_get(loc),
      !!transpose,
      new Float32Array(wasm.instance.exports.memory.buffer, ptr, count * 4),
    );
  env.glUniformMatrix3fv = (loc, count, transpose, ptr) =>
    gl_context.uniformMatrix3fv(
      object_get(loc),
      !!transpose,
      new Float32Array(wasm.instance.exports.memory.buffer, ptr, count * 9),
    );
  env.glUniformMatrix4fv = (loc, count, transpose, ptr) =>
    gl_context.uniformMatrix4fv(
      object_get(loc),
      !!transpose,
      new Float32Array(wasm.instance.exports.memory.buffer, ptr, count * 16),
    );
  env.glUseProgram = (program) => gl_context.useProgram(object_get(program));
  env.glValidateProgram = (program) =>
    gl_context.validateProgram(object_get(program));
  env.glVertexAttrib1f = (index, x) => gl_context.vertexAttrib1f(index, x);
  env.glVertexAttrib1fv = (index, ptr) =>
    gl_context.vertexAttrib1fv(
      index,
      new Float32Array(wasm.instance.exports.memory.buffer, ptr, 1),
    );
  env.glVertexAttrib2f = (index, x, y) =>
    gl_context.vertexAttrib2f(index, x, y);
  env.glVertexAttrib2fv = (index, ptr) =>
    gl_context.vertexAttrib2fv(
      index,
      new Float32Array(wasm.instance.exports.memory.buffer, ptr, 2),
    );
  env.glVertexAttrib3f = (index, x, y, z) =>
    gl_context.vertexAttrib3f(index, x, y, z);
  env.glVertexAttrib3fv = (index, ptr) =>
    gl_context.vertexAttrib3fv(
      index,
      new Float32Array(wasm.instance.exports.memory.buffer, ptr, 3),
    );
  env.glVertexAttrib4f = (index, x, y, z, w) =>
    gl_context.vertexAttrib4f(index, x, y, z, w);
  env.glVertexAttrib4fv = (index, ptr) =>
    gl_context.vertexAttrib4fv(
      index,
      new Float32Array(wasm.instance.exports.memory.buffer, ptr, 4),
    );
  env.glVertexAttribPointer = (index, size, type, normalized, stride, offset) =>
    gl_context.vertexAttribPointer(
      index,
      size,
      type,
      !!normalized,
      stride,
      offset,
    );
  env.glViewport = (x, y, w, h) => gl_context.viewport(x, y, w, h);
  // --- WebGL2 additions ---
  env.glBeginQuery = (target, query) =>
    gl_context.beginQuery(target, object_get(query));
  env.glBeginTransformFeedback = (primitiveMode) =>
    gl_context.beginTransformFeedback(primitiveMode);
  env.glBindBufferBase = (target, index, buffer) =>
    gl_context.bindBufferBase(target, index, object_get(buffer));
  env.glBindBufferRange = (target, index, buffer, offset, size) =>
    gl_context.bindBufferRange(target, index, object_get(buffer), offset, size);
  env.glBindSampler = (unit, sampler) =>
    gl_context.bindSampler(unit, object_get(sampler));
  env.glBindTransformFeedback = (target, tf) =>
    gl_context.bindTransformFeedback(target, object_get(tf));
  env.glBindVertexArray = (vao) => gl_context.bindVertexArray(object_get(vao));
  env.glBlitFramebuffer = (
    sx0,
    sy0,
    sx1,
    sy1,
    dx0,
    dy0,
    dx1,
    dy1,
    mask,
    filter,
  ) =>
    gl_context.blitFramebuffer(
      sx0,
      sy0,
      sx1,
      sy1,
      dx0,
      dy0,
      dx1,
      dy1,
      mask,
      filter,
    );
  env.glClearBufferfi = (buffer, drawbuffer, depth, stencil) =>
    gl_context.clearBufferfi(buffer, drawbuffer, depth, stencil);
  env.glClearBufferfv = (buffer, drawbuffer, ptr) =>
    gl_context.clearBufferfv(
      buffer,
      drawbuffer,
      new Float32Array(wasm.instance.exports.memory.buffer, ptr, 4),
    );
  env.glClearBufferiv = (buffer, drawbuffer, ptr) =>
    gl_context.clearBufferiv(
      buffer,
      drawbuffer,
      new Int32Array(wasm.instance.exports.memory.buffer, ptr, 4),
    );
  env.glClearBufferuiv = (buffer, drawbuffer, ptr) =>
    gl_context.clearBufferuiv(
      buffer,
      drawbuffer,
      new Uint32Array(wasm.instance.exports.memory.buffer, ptr, 4),
    );
  env.glClientWaitSync = (sync, flags, timeout) =>
    gl_context.clientWaitSync(object_get(sync), flags, timeout);
  env.glCompressedTexImage3D = (
    target,
    level,
    fmt,
    w,
    h,
    d,
    border,
    size,
    data,
  ) =>
    gl_context.compressedTexImage3D(
      target,
      level,
      fmt,
      w,
      h,
      d,
      border,
      new Uint8Array(wasm.instance.exports.memory.buffer, data, size),
    );
  env.glCompressedTexSubImage3D = (
    target,
    level,
    x,
    y,
    z,
    w,
    h,
    d,
    fmt,
    size,
    data,
  ) =>
    gl_context.compressedTexSubImage3D(
      target,
      level,
      x,
      y,
      z,
      w,
      h,
      d,
      fmt,
      new Uint8Array(wasm.instance.exports.memory.buffer, data, size),
    );
  env.glCopyBufferSubData = (
    readTarget,
    writeTarget,
    readOffset,
    writeOffset,
    size,
  ) =>
    gl_context.copyBufferSubData(
      readTarget,
      writeTarget,
      readOffset,
      writeOffset,
      size,
    );
  env.glCopyTexSubImage3D = (target, level, xoff, yoff, zoff, x, y, w, h) =>
    gl_context.copyTexSubImage3D(target, level, xoff, yoff, zoff, x, y, w, h);
  env.glCreateQuery = () => object_store(gl_context.createQuery());
  env.glCreateSampler = () => object_store(gl_context.createSampler());
  env.glCreateTransformFeedback = () =>
    object_store(gl_context.createTransformFeedback());
  env.glCreateVertexArray = () => object_store(gl_context.createVertexArray());
  env.glDeleteQuery = (query) => gl_context.deleteQuery(object_get(query));
  env.glDeleteSampler = (sampler) =>
    gl_context.deleteSampler(object_get(sampler));
  env.glDeleteSync = (sync) => gl_context.deleteSync(object_get(sync));
  env.glDeleteTransformFeedback = (tf) =>
    gl_context.deleteTransformFeedback(object_get(tf));
  env.glDeleteVertexArray = (vao) =>
    gl_context.deleteVertexArray(object_get(vao));
  env.glDrawArraysInstanced = (mode, first, count, instanceCount) =>
    gl_context.drawArraysInstanced(mode, first, count, instanceCount);
  env.glDrawBuffers = (n, ptr) =>
    gl_context.drawBuffers([
      ...new Uint32Array(wasm.instance.exports.memory.buffer, ptr, n),
    ]);
  env.glDrawElementsInstanced = (mode, count, type, offset, instanceCount) =>
    gl_context.drawElementsInstanced(mode, count, type, offset, instanceCount);
  env.glDrawRangeElements = (mode, start, end, count, type, offset) =>
    gl_context.drawRangeElements(mode, start, end, count, type, offset);
  env.glEndQuery = (target) => gl_context.endQuery(target);
  env.glEndTransformFeedback = () => gl_context.endTransformFeedback();
  env.glFenceSync = (condition, flags) =>
    object_store(gl_context.fenceSync(condition, flags));
  env.glFramebufferTextureLayer = (target, attachment, tex, level, layer) =>
    gl_context.framebufferTextureLayer(
      target,
      attachment,
      object_get(tex),
      level,
      layer,
    );
  env.glGetFragDataLocation = (program, name) =>
    gl_context.getFragDataLocation(
      object_get(program),
      get_cstring(wasm.instance.exports.memory, name),
    );
  env.glGetUniformBlockIndex = (program, name) =>
    gl_context.getUniformBlockIndex(
      object_get(program),
      get_cstring(wasm.instance.exports.memory, name),
    );
  env.glInvalidateFramebuffer = (target, n, ptr) =>
    gl_context.invalidateFramebuffer(target, [
      ...new Uint32Array(wasm.instance.exports.memory.buffer, ptr, n),
    ]);
  env.glInvalidateSubFramebuffer = (target, n, ptr, x, y, w, h) =>
    gl_context.invalidateSubFramebuffer(
      target,
      [...new Uint32Array(wasm.instance.exports.memory.buffer, ptr, n)],
      x,
      y,
      w,
      h,
    );
  ((env.glIsQuery = (query) =>
    env.gl_context.isQuery(object_get(query)) ? 1 : 0),
    (env.glIsSampler = (sampler) =>
      env.gl_context.isSampler(object_get(sampler)) ? 1 : 0),
    (env.glIsSync = (sync) =>
      env.gl_context.isSync(object_get(sync)) ? 1 : 0));
  ((env.glIsTransformFeedback = (tf) =>
    env.gl_context.isTransformFeedback(object_get(tf)) ? 1 : 0),
    (env.glIsVertexArray = (vao) =>
      env.gl_context.isVertexArray(object_get(vao)) ? 1 : 0),
    (env.glPauseTransformFeedback = () => gl_context.pauseTransformFeedback()));
  env.glReadBuffer = (src) => gl_context.readBuffer(src);
  env.glRenderbufferStorageMultisample = (target, samples, fmt, w, h) =>
    gl_context.renderbufferStorageMultisample(target, samples, fmt, w, h);
  env.glResumeTransformFeedback = () => gl_context.resumeTransformFeedback();
  env.glSamplerParameterf = (sampler, pname, param) =>
    gl_context.samplerParameterf(object_get(sampler), pname, param);
  env.glSamplerParameteri = (sampler, pname, param) =>
    gl_context.samplerParameteri(object_get(sampler), pname, param);
  env.glTexImage3D = (
    target,
    level,
    ifmt,
    w,
    h,
    d,
    border,
    fmt,
    type,
    pixels,
  ) =>
    gl_context.texImage3D(
      target,
      level,
      ifmt,
      w,
      h,
      d,
      border,
      fmt,
      type,
      pixels
        ? new Uint8Array(wasm.instance.exports.memory.buffer, pixels)
        : null,
    );
  env.glTexStorage2D = (target, levels, fmt, w, h) =>
    gl_context.texStorage2D(target, levels, fmt, w, h);
  env.glTexStorage3D = (target, levels, fmt, w, h, d) =>
    gl_context.texStorage3D(target, levels, fmt, w, h, d);
  env.glTexSubImage3D = (target, level, x, y, z, w, h, d, fmt, type, pixels) =>
    gl_context.texSubImage3D(
      target,
      level,
      x,
      y,
      z,
      w,
      h,
      d,
      fmt,
      type,
      new Uint8Array(wasm.instance.exports.memory.buffer, pixels),
    );
  env.glUniform1ui = (loc, v0) => gl_context.uniform1ui(object_get(loc), v0);
  env.glUniform1uiv = (loc, count, ptr) =>
    gl_context.uniform1uiv(
      object_get(loc),
      new Uint32Array(wasm.instance.exports.memory.buffer, ptr, count),
    );
  env.glUniform2ui = (loc, v0, v1) =>
    gl_context.uniform2ui(object_get(loc), v0, v1);
  env.glUniform2uiv = (loc, count, ptr) =>
    gl_context.uniform2uiv(
      object_get(loc),
      new Uint32Array(wasm.instance.exports.memory.buffer, ptr, count * 2),
    );
  env.glUniform3ui = (loc, v0, v1, v2) =>
    gl_context.uniform3ui(object_get(loc), v0, v1, v2);
  env.glUniform3uiv = (loc, count, ptr) =>
    gl_context.uniform3uiv(
      object_get(loc),
      new Uint32Array(wasm.instance.exports.memory.buffer, ptr, count * 3),
    );
  env.glUniform4ui = (loc, v0, v1, v2, v3) =>
    gl_context.uniform4ui(object_get(loc), v0, v1, v2, v3);
  env.glUniform4uiv = (loc, count, ptr) =>
    gl_context.uniform4uiv(
      object_get(loc),
      new Uint32Array(wasm.instance.exports.memory.buffer, ptr, count * 4),
    );
  env.glUniformBlockBinding = (program, blockIndex, blockBinding) =>
    gl_context.uniformBlockBinding(
      object_get(program),
      blockIndex,
      blockBinding,
    );
  env.glUniformMatrix2x3fv = (loc, count, transpose, ptr) =>
    gl_context.uniformMatrix2x3fv(
      object_get(loc),
      !!transpose,
      new Float32Array(wasm.instance.exports.memory.buffer, ptr, count * 6),
    );
  env.glUniformMatrix2x4fv = (loc, count, transpose, ptr) =>
    gl_context.uniformMatrix2x4fv(
      object_get(loc),
      !!transpose,
      new Float32Array(wasm.instance.exports.memory.buffer, ptr, count * 8),
    );
  env.glUniformMatrix3x2fv = (loc, count, transpose, ptr) =>
    gl_context.uniformMatrix3x2fv(
      object_get(loc),
      !!transpose,
      new Float32Array(wasm.instance.exports.memory.buffer, ptr, count * 6),
    );
  env.glUniformMatrix3x4fv = (loc, count, transpose, ptr) =>
    gl_context.uniformMatrix3x4fv(
      object_get(loc),
      !!transpose,
      new Float32Array(wasm.instance.exports.memory.buffer, ptr, count * 12),
    );
  env.glUniformMatrix4x2fv = (loc, count, transpose, ptr) =>
    gl_context.uniformMatrix4x2fv(
      object_get(loc),
      !!transpose,
      new Float32Array(wasm.instance.exports.memory.buffer, ptr, count * 8),
    );
  env.glUniformMatrix4x3fv = (loc, count, transpose, ptr) =>
    gl_context.uniformMatrix4x3fv(
      object_get(loc),
      !!transpose,
      new Float32Array(wasm.instance.exports.memory.buffer, ptr, count * 12),
    );
  env.glVertexAttribDivisor = (index, divisor) =>
    gl_context.vertexAttribDivisor(index, divisor);
  env.glVertexAttribI4i = (index, x, y, z, w) =>
    gl_context.vertexAttribI4i(index, x, y, z, w);
  env.glVertexAttribI4iv = (index, ptr) =>
    gl_context.vertexAttribI4iv(
      index,
      new Int32Array(wasm.instance.exports.memory.buffer, ptr, 4),
    );
  env.glVertexAttribI4ui = (index, x, y, z, w) =>
    gl_context.vertexAttribI4ui(index, x, y, z, w);
  env.glVertexAttribI4uiv = (index, ptr) =>
    gl_context.vertexAttribI4uiv(
      index,
      new Uint32Array(wasm.instance.exports.memory.buffer, ptr, 4),
    );
  env.glVertexAttribIPointer = (index, size, type, stride, offset) =>
    gl_context.vertexAttribIPointer(index, size, type, stride, offset);
  env.glWaitSync = (sync, flags, timeout) =>
    gl_context.waitSync(object_get(sync), flags, timeout);
}

export function ioilib_start(bytes, element, dirname = ".", files = []) {
  let args = ["./ioilibTestProgram", "arg1", "arg2"];
  let env = [""];

  (async () => {
    async function load_external_file(path) {
      return new File(await (await (await fetch(path)).blob()).arrayBuffer());
    }
    let fds = [
      undefined,
      ConsoleStdout.lineBuffered((msg) => console.log(`${msg}`)),
      ConsoleStdout.lineBuffered((msg) => console.warn(`${msg}`)),
      new PreopenDirectory(".", [
        [
          dirname,
          new Directory(
            await (async function () {
              let dir = new Map();
              for (let file of files) {
                dir.set(file, await load_external_file(dirname + "/" + file));
              }
              return dir;
            })(),
          ),
        ],
      ]),
    ];
    let wasi = new WASI(args, env, fds);

    canvas = element;

    imports = {
      wasi_snapshot_preview1: wasi.wasiImport,
      env: {
        memory: new WebAssembly.Memory({
          initial: 256,
          maximum: 65536,
          shared: true,
        }),
        iljs_window_setup: iljs_window_setup,
        iljs_kickoff_loop: () => {
          function loop() {
            wasm.instance.exports.iljs_do_loop();
            requestAnimationFrame(loop);
          }
          requestAnimationFrame(loop);
        },
      },
    };
    gl_populate(imports.env);

    /* add all the avaliable opengl functions to the imports table */
    gl_context = canvas.getContext("webgl2");
    if (gl_context === null) {
      alert("WebGL unsupported");
      return;
    }

    WebAssembly.instantiate(bytes, imports).then((w) => {
      wasm = w;
      wasi.initialize(w.instance);
      wasi.start(w.instance);
    });
  })();
}
