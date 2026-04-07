import {
  WASI,
  ConsoleStdout,
} from "https://cdn.jsdelivr.net/npm/@bjorn3/browser_wasi_shim@0.4.2/dist/index.min.js";

var canvas;
var wasm;
var gl_context;
var imports = {};
var func;

const objectTable = new Map();
let nextHandle = 1; // start at 1 so 0 can mean null

function storeObject(obj) {
  if (obj === undefined || obj === null) return 0;
  const handle = nextHandle++;
  objectTable.set(handle, obj);
  return handle;
}

function getObject(handle) {
  return objectTable.get(handle) ?? null;
}

function readCString(memory, ptr) {
  const bytes = new Uint8Array(memory.buffer);
  let end = ptr;
  while (bytes[end] !== 0) end++;
  return new TextDecoder().decode(bytes.subarray(ptr, end));
}

function iljs_window_setup(name, width, height) {
  document.title = readCString(wasm.instance.exports.memory, name);
  canvas.style.width = width + "px";
  canvas.style.height = height + "px";

  gl_context.clearColor(0.0, 0.0, 0.0, 1.0);
  gl_context.clear(gl_context.COLOR_BUFFER_BIT);
}

function iljs_win_loop() {}

export function ioilib_start(bytes, element) {
  let args = ["./ioilibTestProgram", "arg1", "arg2"];
  let env = [""];
  let fds = [
    undefined,
    ConsoleStdout.lineBuffered((msg) => console.log(`${msg}`)),
    ConsoleStdout.lineBuffered((msg) => console.warn(`${msg}`)),
  ];
  let wasi = new WASI(args, env, fds);

  canvas = element;

  imports = {
    wasi_snapshot_preview1: wasi.wasiImport,
    env: {
      iljs_window_setup: iljs_window_setup,
      iljs_window_loop: (f) => {
        requestAnimationFrame(wasm.instance.exports.iljs_func_loop);
      },

      glActiveTexture: (texture) => gl_context.activeTexture(texture),
      glAttachShader: (program, shader) =>
        gl_context.attachShader(getObject(program), getObject(shader)),
      glBindAttribLocation: (program, index, name) =>
        gl_context.bindAttribLocation(
          getObject(program),
          index,
          readCString(wasm.instance.exports.memory, name),
        ),
      glBindBuffer: (target, buffer) =>
        gl_context.bindBuffer(target, getObject(buffer)),
      glBindFramebuffer: (target, fb) =>
        gl_context.bindFramebuffer(target, getObject(fb)),
      glBindRenderbuffer: (target, rb) =>
        gl_context.bindRenderbuffer(target, getObject(rb)),
      glBindTexture: (target, tex) =>
        gl_context.bindTexture(target, getObject(tex)),
      glBlendColor: (r, g, b, a) => gl_context.blendColor(r, g, b, a),
      glBlendEquation: (mode) => gl_context.blendEquation(mode),
      glBlendEquationSeparate: (modeRGB, modeAlpha) =>
        gl_context.blendEquationSeparate(modeRGB, modeAlpha),
      glBlendFunc: (sfactor, dfactor) => gl_context.blendFunc(sfactor, dfactor),
      glBlendFuncSeparate: (srcRGB, dstRGB, srcAlpha, dstAlpha) =>
        gl_context.blendFuncSeparate(srcRGB, dstRGB, srcAlpha, dstAlpha),
      glBufferData: (target, size, data, usage) =>
        gl_context.bufferData(
          target,
          new Uint8Array(wasm.instance.exports.memory.buffer, data, size),
          usage,
        ),
      glBufferSubData: (target, offset, size, data) =>
        gl_context.bufferSubData(
          target,
          offset,
          new Uint8Array(wasm.instance.exports.memory.buffer, data, size),
        ),
      glCheckFramebufferStatus: (target) =>
        gl_context.checkFramebufferStatus(target),
      glClear: (mask) => gl_context.clear(mask),
      glClearColor: (r, g, b, a) => gl_context.clearColor(r, g, b, a),
      glClearDepth: (depth) => gl_context.clearDepth(depth),
      glClearStencil: (s) => gl_context.clearStencil(s),
      glColorMask: (r, g, b, a) => gl_context.colorMask(!!r, !!g, !!b, !!a),
      glCompileShader: (shader) => gl_context.compileShader(getObject(shader)),
      glCompressedTexImage2D: (target, level, fmt, w, h, border, size, data) =>
        gl_context.compressedTexImage2D(
          target,
          level,
          fmt,
          w,
          h,
          border,
          new Uint8Array(wasm.instance.exports.memory.buffer, data, size),
        ),
      glCompressedTexSubImage2D: (target, level, x, y, w, h, fmt, size, data) =>
        gl_context.compressedTexSubImage2D(
          target,
          level,
          x,
          y,
          w,
          h,
          fmt,
          new Uint8Array(wasm.instance.exports.memory.buffer, data, size),
        ),
      glCopyTexImage2D: (target, level, fmt, x, y, w, h, border) =>
        gl_context.copyTexImage2D(target, level, fmt, x, y, w, h, border),
      glCopyTexSubImage2D: (target, level, xoff, yoff, x, y, w, h) =>
        gl_context.copyTexSubImage2D(target, level, xoff, yoff, x, y, w, h),
      glCreateBuffer: () => storeObject(gl_context.createBuffer()),
      glCreateFramebuffer: () => storeObject(gl_context.createFramebuffer()),
      glCreateProgram: () => storeObject(gl_context.createProgram()),
      glCreateRenderbuffer: () => storeObject(gl_context.createRenderbuffer()),
      glCreateShader: (type) => storeObject(gl_context.createShader(type)),
      glCreateTexture: () => storeObject(gl_context.createTexture()),
      glCullFace: (mode) => gl_context.cullFace(mode),
      glDeleteBuffer: (buf) => gl_context.deleteBuffer(getObject(buf)),
      glDeleteFramebuffer: (fb) => gl_context.deleteFramebuffer(getObject(fb)),
      glDeleteProgram: (prog) => gl_context.deleteProgram(getObject(prog)),
      glDeleteRenderbuffer: (rb) =>
        gl_context.deleteRenderbuffer(getObject(rb)),
      glDeleteShader: (shader) => gl_context.deleteShader(getObject(shader)),
      glDeleteTexture: (tex) => gl_context.deleteTexture(getObject(tex)),
      glDepthFunc: (func) => gl_context.depthFunc(func),
      glDepthMask: (flag) => gl_context.depthMask(!!flag),
      glDepthRange: (near, far) => gl_context.depthRange(near, far),
      glDetachShader: (program, shader) =>
        gl_context.detachShader(getObject(program), getObject(shader)),
      glDisable: (cap) => gl_context.disable(cap),
      glDisableVertexAttribArray: (index) =>
        gl_context.disableVertexAttribArray(index),
      glDrawArrays: (mode, first, count) =>
        gl_context.drawArrays(mode, first, count),
      glDrawElements: (mode, count, type, offset) =>
        gl_context.drawElements(mode, count, type, offset),
      glEnable: (cap) => gl_context.enable(cap),
      glEnableVertexAttribArray: (index) =>
        gl_context.enableVertexAttribArray(index),
      glFinish: () => gl_context.finish(),
      glFlush: () => gl_context.flush(),
      glFramebufferRenderbuffer: (target, attachment, rbtarget, rb) =>
        gl_context.framebufferRenderbuffer(
          target,
          attachment,
          rbtarget,
          getObject(rb),
        ),
      glFramebufferTexture2D: (target, attachment, textarget, tex, level) =>
        gl_context.framebufferTexture2D(
          target,
          attachment,
          textarget,
          getObject(tex),
          level,
        ),
      glFrontFace: (mode) => gl_context.frontFace(mode),
      glGenerateMipmap: (target) => gl_context.generateMipmap(target),
      glGetAttribLocation: (program, name) =>
        gl_context.getAttribLocation(
          getObject(program),
          readCString(wasm.instance.exports.memory, name),
        ),
      glGetError: () => gl_context.getError(),
      glGetExtension: (name) =>
        storeObject(
          gl_context.getExtension(
            readCString(wasm.instance.exports.memory, name),
          ),
        ),
      glGetProgramInfoLog: (program, bufSize, lengthPtr, infoLog) => {
        const log = gl_context.getProgramInfoLog(getObject(program)) ?? "";
        const bytes = new TextEncoder().encode(log.substring(0, bufSize - 1));
        new Uint8Array(
          wasm.instance.exports.memory.buffer,
          infoLog,
          bytes.length + 1,
        ).set([...bytes, 0]);
        if (lengthPtr)
          new Int32Array(wasm.instance.exports.memory.buffer, lengthPtr, 1)[0] =
            bytes.length;
      },
      glGetShaderInfoLog: (shader, bufSize, lengthPtr, infoLog) => {
        const log = gl_context.getShaderInfoLog(getObject(shader)) ?? "";
        const bytes = new TextEncoder().encode(log.substring(0, bufSize - 1));
        new Uint8Array(
          wasm.instance.exports.memory.buffer,
          infoLog,
          bytes.length + 1,
        ).set([...bytes, 0]);
        if (lengthPtr)
          new Int32Array(wasm.instance.exports.memory.buffer, lengthPtr, 1)[0] =
            bytes.length;
      },
      glGetShaderPrecisionFormat: (shaderType, precType, rangePtr, precPtr) => {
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
      },
      glGetUniformLocation: (program, name) =>
        storeObject(
          gl_context.getUniformLocation(
            getObject(program),
            readCString(wasm.instance.exports.memory, name),
          ),
        ),
      glHint: (target, mode) => gl_context.hint(target, mode),
      glIsBuffer: (buf) => (gl_context.isBuffer(getObject(buf)) ? 1 : 0),
      glIsEnabled: (cap) => (gl_context.isEnabled(cap) ? 1 : 0),
      glIsFramebuffer: (fb) =>
        gl_context.isFramebuffer(getObject(fb)) ? 1 : 0,
      glIsProgram: (prog) => (gl_context.isProgram(getObject(prog)) ? 1 : 0),
      glIsRenderbuffer: (rb) =>
        gl_context.isRenderbuffer(getObject(rb)) ? 1 : 0,
      glIsShader: (shader) => (gl_context.isShader(getObject(shader)) ? 1 : 0),
      glIsTexture: (tex) => (gl_context.isTexture(getObject(tex)) ? 1 : 0),
      glLineWidth: (width) => gl_context.lineWidth(width),
      glLinkProgram: (program) => gl_context.linkProgram(getObject(program)),
      glPixelStorei: (pname, param) => gl_context.pixelStorei(pname, param),
      glPolygonOffset: (factor, units) =>
        gl_context.polygonOffset(factor, units),
      glReadPixels: (x, y, w, h, fmt, type, pixels) =>
        gl_context.readPixels(
          x,
          y,
          w,
          h,
          fmt,
          type,
          new Uint8Array(wasm.instance.exports.memory.buffer, pixels),
        ),
      glRenderbufferStorage: (target, fmt, w, h) =>
        gl_context.renderbufferStorage(target, fmt, w, h),
      glSampleCoverage: (value, invert) =>
        gl_context.sampleCoverage(value, !!invert),
      glScissor: (x, y, w, h) => gl_context.scissor(x, y, w, h),
      glShaderSource: (shader, src) =>
        gl_context.shaderSource(
          getObject(shader),
          readCString(wasm.instance.exports.memory, src),
        ),
      glStencilFunc: (func, ref, mask) =>
        gl_context.stencilFunc(func, ref, mask),
      glStencilFuncSeparate: (face, func, ref, mask) =>
        gl_context.stencilFuncSeparate(face, func, ref, mask),
      glStencilMask: (mask) => gl_context.stencilMask(mask),
      glStencilMaskSeparate: (face, mask) =>
        gl_context.stencilMaskSeparate(face, mask),
      glStencilOp: (fail, zfail, zpass) =>
        gl_context.stencilOp(fail, zfail, zpass),
      glStencilOpSeparate: (face, sfail, dpfail, dppass) =>
        gl_context.stencilOpSeparate(face, sfail, dpfail, dppass),
      glTexImage2D: (target, level, ifmt, w, h, border, fmt, type, pixels) =>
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
        ),
      glTexParameterf: (target, pname, param) =>
        gl_context.texParameterf(target, pname, param),
      glTexParameteri: (target, pname, param) =>
        gl_context.texParameteri(target, pname, param),
      glTexSubImage2D: (target, level, x, y, w, h, fmt, type, pixels) =>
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
        ),
      glUniform1f: (loc, v0) => gl_context.uniform1f(getObject(loc), v0),
      glUniform1fv: (loc, count, ptr) =>
        gl_context.uniform1fv(
          getObject(loc),
          new Float32Array(wasm.instance.exports.memory.buffer, ptr, count),
        ),
      glUniform1i: (loc, v0) => gl_context.uniform1i(getObject(loc), v0),
      glUniform1iv: (loc, count, ptr) =>
        gl_context.uniform1iv(
          getObject(loc),
          new Int32Array(wasm.instance.exports.memory.buffer, ptr, count),
        ),
      glUniform2f: (loc, v0, v1) =>
        gl_context.uniform2f(getObject(loc), v0, v1),
      glUniform2fv: (loc, count, ptr) =>
        gl_context.uniform2fv(
          getObject(loc),
          new Float32Array(wasm.instance.exports.memory.buffer, ptr, count * 2),
        ),
      glUniform2i: (loc, v0, v1) =>
        gl_context.uniform2i(getObject(loc), v0, v1),
      glUniform2iv: (loc, count, ptr) =>
        gl_context.uniform2iv(
          getObject(loc),
          new Int32Array(wasm.instance.exports.memory.buffer, ptr, count * 2),
        ),
      glUniform3f: (loc, v0, v1, v2) =>
        gl_context.uniform3f(getObject(loc), v0, v1, v2),
      glUniform3fv: (loc, count, ptr) =>
        gl_context.uniform3fv(
          getObject(loc),
          new Float32Array(wasm.instance.exports.memory.buffer, ptr, count * 3),
        ),
      glUniform3i: (loc, v0, v1, v2) =>
        gl_context.uniform3i(getObject(loc), v0, v1, v2),
      glUniform3iv: (loc, count, ptr) =>
        gl_context.uniform3iv(
          getObject(loc),
          new Int32Array(wasm.instance.exports.memory.buffer, ptr, count * 3),
        ),
      glUniform4f: (loc, v0, v1, v2, v3) =>
        gl_context.uniform4f(getObject(loc), v0, v1, v2, v3),
      glUniform4fv: (loc, count, ptr) =>
        gl_context.uniform4fv(
          getObject(loc),
          new Float32Array(wasm.instance.exports.memory.buffer, ptr, count * 4),
        ),
      glUniform4i: (loc, v0, v1, v2, v3) =>
        gl_context.uniform4i(getObject(loc), v0, v1, v2, v3),
      glUniform4iv: (loc, count, ptr) =>
        gl_context.uniform4iv(
          getObject(loc),
          new Int32Array(wasm.instance.exports.memory.buffer, ptr, count * 4),
        ),
      glUniformMatrix2fv: (loc, count, transpose, ptr) =>
        gl_context.uniformMatrix2fv(
          getObject(loc),
          !!transpose,
          new Float32Array(wasm.instance.exports.memory.buffer, ptr, count * 4),
        ),
      glUniformMatrix3fv: (loc, count, transpose, ptr) =>
        gl_context.uniformMatrix3fv(
          getObject(loc),
          !!transpose,
          new Float32Array(wasm.instance.exports.memory.buffer, ptr, count * 9),
        ),
      glUniformMatrix4fv: (loc, count, transpose, ptr) =>
        gl_context.uniformMatrix4fv(
          getObject(loc),
          !!transpose,
          new Float32Array(
            wasm.instance.exports.memory.buffer,
            ptr,
            count * 16,
          ),
        ),
      glUseProgram: (program) => gl_context.useProgram(getObject(program)),
      glValidateProgram: (program) =>
        gl_context.validateProgram(getObject(program)),
      glVertexAttrib1f: (index, x) => gl_context.vertexAttrib1f(index, x),
      glVertexAttrib1fv: (index, ptr) =>
        gl_context.vertexAttrib1fv(
          index,
          new Float32Array(wasm.instance.exports.memory.buffer, ptr, 1),
        ),
      glVertexAttrib2f: (index, x, y) => gl_context.vertexAttrib2f(index, x, y),
      glVertexAttrib2fv: (index, ptr) =>
        gl_context.vertexAttrib2fv(
          index,
          new Float32Array(wasm.instance.exports.memory.buffer, ptr, 2),
        ),
      glVertexAttrib3f: (index, x, y, z) =>
        gl_context.vertexAttrib3f(index, x, y, z),
      glVertexAttrib3fv: (index, ptr) =>
        gl_context.vertexAttrib3fv(
          index,
          new Float32Array(wasm.instance.exports.memory.buffer, ptr, 3),
        ),
      glVertexAttrib4f: (index, x, y, z, w) =>
        gl_context.vertexAttrib4f(index, x, y, z, w),
      glVertexAttrib4fv: (index, ptr) =>
        gl_context.vertexAttrib4fv(
          index,
          new Float32Array(wasm.instance.exports.memory.buffer, ptr, 4),
        ),
      glVertexAttribPointer: (index, size, type, normalized, stride, offset) =>
        gl_context.vertexAttribPointer(
          index,
          size,
          type,
          !!normalized,
          stride,
          offset,
        ),
      glViewport: (x, y, w, h) => gl_context.viewport(x, y, w, h),

      // --- WebGL2 additions ---
      glBeginQuery: (target, query) =>
        gl_context.beginQuery(target, getObject(query)),
      glBeginTransformFeedback: (primitiveMode) =>
        gl_context.beginTransformFeedback(primitiveMode),
      glBindBufferBase: (target, index, buffer) =>
        gl_context.bindBufferBase(target, index, getObject(buffer)),
      glBindBufferRange: (target, index, buffer, offset, size) =>
        gl_context.bindBufferRange(
          target,
          index,
          getObject(buffer),
          offset,
          size,
        ),
      glBindSampler: (unit, sampler) =>
        gl_context.bindSampler(unit, getObject(sampler)),
      glBindTransformFeedback: (target, tf) =>
        gl_context.bindTransformFeedback(target, getObject(tf)),
      glBindVertexArray: (vao) => gl_context.bindVertexArray(getObject(vao)),
      glBlitFramebuffer: (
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
        ),
      glClearBufferfi: (buffer, drawbuffer, depth, stencil) =>
        gl_context.clearBufferfi(buffer, drawbuffer, depth, stencil),
      glClearBufferfv: (buffer, drawbuffer, ptr) =>
        gl_context.clearBufferfv(
          buffer,
          drawbuffer,
          new Float32Array(wasm.instance.exports.memory.buffer, ptr, 4),
        ),
      glClearBufferiv: (buffer, drawbuffer, ptr) =>
        gl_context.clearBufferiv(
          buffer,
          drawbuffer,
          new Int32Array(wasm.instance.exports.memory.buffer, ptr, 4),
        ),
      glClearBufferuiv: (buffer, drawbuffer, ptr) =>
        gl_context.clearBufferuiv(
          buffer,
          drawbuffer,
          new Uint32Array(wasm.instance.exports.memory.buffer, ptr, 4),
        ),
      glClientWaitSync: (sync, flags, timeout) =>
        gl_context.clientWaitSync(getObject(sync), flags, timeout),
      glCompressedTexImage3D: (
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
        ),
      glCompressedTexSubImage3D: (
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
        ),
      glCopyBufferSubData: (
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
        ),
      glCopyTexSubImage3D: (target, level, xoff, yoff, zoff, x, y, w, h) =>
        gl_context.copyTexSubImage3D(
          target,
          level,
          xoff,
          yoff,
          zoff,
          x,
          y,
          w,
          h,
        ),
      glCreateQuery: () => storeObject(gl_context.createQuery()),
      glCreateSampler: () => storeObject(gl_context.createSampler()),
      glCreateTransformFeedback: () =>
        storeObject(gl_context.createTransformFeedback()),
      glCreateVertexArray: () => storeObject(gl_context.createVertexArray()),
      glDeleteQuery: (query) => gl_context.deleteQuery(getObject(query)),
      glDeleteSampler: (sampler) =>
        gl_context.deleteSampler(getObject(sampler)),
      glDeleteSync: (sync) => gl_context.deleteSync(getObject(sync)),
      glDeleteTransformFeedback: (tf) =>
        gl_context.deleteTransformFeedback(getObject(tf)),
      glDeleteVertexArray: (vao) =>
        gl_context.deleteVertexArray(getObject(vao)),
      glDrawArraysInstanced: (mode, first, count, instanceCount) =>
        gl_context.drawArraysInstanced(mode, first, count, instanceCount),
      glDrawBuffers: (n, ptr) =>
        gl_context.drawBuffers([
          ...new Uint32Array(wasm.instance.exports.memory.buffer, ptr, n),
        ]),
      glDrawElementsInstanced: (mode, count, type, offset, instanceCount) =>
        gl_context.drawElementsInstanced(
          mode,
          count,
          type,
          offset,
          instanceCount,
        ),
      glDrawRangeElements: (mode, start, end, count, type, offset) =>
        gl_context.drawRangeElements(mode, start, end, count, type, offset),
      glEndQuery: (target) => gl_context.endQuery(target),
      glEndTransformFeedback: () => gl_context.endTransformFeedback(),
      glFenceSync: (condition, flags) =>
        storeObject(gl_context.fenceSync(condition, flags)),
      glFramebufferTextureLayer: (target, attachment, tex, level, layer) =>
        gl_context.framebufferTextureLayer(
          target,
          attachment,
          getObject(tex),
          level,
          layer,
        ),
      glGetFragDataLocation: (program, name) =>
        gl_context.getFragDataLocation(
          getObject(program),
          readCString(wasm.instance.exports.memory, name),
        ),
      glGetUniformBlockIndex: (program, name) =>
        gl_context.getUniformBlockIndex(
          getObject(program),
          readCString(wasm.instance.exports.memory, name),
        ),
      glInvalidateFramebuffer: (target, n, ptr) =>
        gl_context.invalidateFramebuffer(target, [
          ...new Uint32Array(wasm.instance.exports.memory.buffer, ptr, n),
        ]),
      glInvalidateSubFramebuffer: (target, n, ptr, x, y, w, h) =>
        gl_context.invalidateSubFramebuffer(
          target,
          [...new Uint32Array(wasm.instance.exports.memory.buffer, ptr, n)],
          x,
          y,
          w,
          h,
        ),
      glIsQuery: (query) => (gl_context.isQuery(getObject(query)) ? 1 : 0),
      glIsSampler: (sampler) =>
        gl_context.isSampler(getObject(sampler)) ? 1 : 0,
      glIsSync: (sync) => (gl_context.isSync(getObject(sync)) ? 1 : 0),
      glIsTransformFeedback: (tf) =>
        gl_context.isTransformFeedback(getObject(tf)) ? 1 : 0,
      glIsVertexArray: (vao) =>
        gl_context.isVertexArray(getObject(vao)) ? 1 : 0,
      glPauseTransformFeedback: () => gl_context.pauseTransformFeedback(),
      glReadBuffer: (src) => gl_context.readBuffer(src),
      glRenderbufferStorageMultisample: (target, samples, fmt, w, h) =>
        gl_context.renderbufferStorageMultisample(target, samples, fmt, w, h),
      glResumeTransformFeedback: () => gl_context.resumeTransformFeedback(),
      glSamplerParameterf: (sampler, pname, param) =>
        gl_context.samplerParameterf(getObject(sampler), pname, param),
      glSamplerParameteri: (sampler, pname, param) =>
        gl_context.samplerParameteri(getObject(sampler), pname, param),
      glTexImage3D: (target, level, ifmt, w, h, d, border, fmt, type, pixels) =>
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
        ),
      glTexStorage2D: (target, levels, fmt, w, h) =>
        gl_context.texStorage2D(target, levels, fmt, w, h),
      glTexStorage3D: (target, levels, fmt, w, h, d) =>
        gl_context.texStorage3D(target, levels, fmt, w, h, d),
      glTexSubImage3D: (target, level, x, y, z, w, h, d, fmt, type, pixels) =>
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
        ),
      glUniform1ui: (loc, v0) => gl_context.uniform1ui(getObject(loc), v0),
      glUniform1uiv: (loc, count, ptr) =>
        gl_context.uniform1uiv(
          getObject(loc),
          new Uint32Array(wasm.instance.exports.memory.buffer, ptr, count),
        ),
      glUniform2ui: (loc, v0, v1) =>
        gl_context.uniform2ui(getObject(loc), v0, v1),
      glUniform2uiv: (loc, count, ptr) =>
        gl_context.uniform2uiv(
          getObject(loc),
          new Uint32Array(wasm.instance.exports.memory.buffer, ptr, count * 2),
        ),
      glUniform3ui: (loc, v0, v1, v2) =>
        gl_context.uniform3ui(getObject(loc), v0, v1, v2),
      glUniform3uiv: (loc, count, ptr) =>
        gl_context.uniform3uiv(
          getObject(loc),
          new Uint32Array(wasm.instance.exports.memory.buffer, ptr, count * 3),
        ),
      glUniform4ui: (loc, v0, v1, v2, v3) =>
        gl_context.uniform4ui(getObject(loc), v0, v1, v2, v3),
      glUniform4uiv: (loc, count, ptr) =>
        gl_context.uniform4uiv(
          getObject(loc),
          new Uint32Array(wasm.instance.exports.memory.buffer, ptr, count * 4),
        ),
      glUniformBlockBinding: (program, blockIndex, blockBinding) =>
        gl_context.uniformBlockBinding(
          getObject(program),
          blockIndex,
          blockBinding,
        ),
      glUniformMatrix2x3fv: (loc, count, transpose, ptr) =>
        gl_context.uniformMatrix2x3fv(
          getObject(loc),
          !!transpose,
          new Float32Array(wasm.instance.exports.memory.buffer, ptr, count * 6),
        ),
      glUniformMatrix2x4fv: (loc, count, transpose, ptr) =>
        gl_context.uniformMatrix2x4fv(
          getObject(loc),
          !!transpose,
          new Float32Array(wasm.instance.exports.memory.buffer, ptr, count * 8),
        ),
      glUniformMatrix3x2fv: (loc, count, transpose, ptr) =>
        gl_context.uniformMatrix3x2fv(
          getObject(loc),
          !!transpose,
          new Float32Array(wasm.instance.exports.memory.buffer, ptr, count * 6),
        ),
      glUniformMatrix3x4fv: (loc, count, transpose, ptr) =>
        gl_context.uniformMatrix3x4fv(
          getObject(loc),
          !!transpose,
          new Float32Array(
            wasm.instance.exports.memory.buffer,
            ptr,
            count * 12,
          ),
        ),
      glUniformMatrix4x2fv: (loc, count, transpose, ptr) =>
        gl_context.uniformMatrix4x2fv(
          getObject(loc),
          !!transpose,
          new Float32Array(wasm.instance.exports.memory.buffer, ptr, count * 8),
        ),
      glUniformMatrix4x3fv: (loc, count, transpose, ptr) =>
        gl_context.uniformMatrix4x3fv(
          getObject(loc),
          !!transpose,
          new Float32Array(
            wasm.instance.exports.memory.buffer,
            ptr,
            count * 12,
          ),
        ),
      glVertexAttribDivisor: (index, divisor) =>
        gl_context.vertexAttribDivisor(index, divisor),
      glVertexAttribI4i: (index, x, y, z, w) =>
        gl_context.vertexAttribI4i(index, x, y, z, w),
      glVertexAttribI4iv: (index, ptr) =>
        gl_context.vertexAttribI4iv(
          index,
          new Int32Array(wasm.instance.exports.memory.buffer, ptr, 4),
        ),
      glVertexAttribI4ui: (index, x, y, z, w) =>
        gl_context.vertexAttribI4ui(index, x, y, z, w),
      glVertexAttribI4uiv: (index, ptr) =>
        gl_context.vertexAttribI4uiv(
          index,
          new Uint32Array(wasm.instance.exports.memory.buffer, ptr, 4),
        ),
      glVertexAttribIPointer: (index, size, type, stride, offset) =>
        gl_context.vertexAttribIPointer(index, size, type, stride, offset),
      glWaitSync: (sync, flags, timeout) =>
        gl_context.waitSync(getObject(sync), flags, timeout),
    },
  };

  imports.env.memoryBase = 0;
  imports.env.memory = new WebAssembly.Memory({ initial: 256 });
  imports.env.tableBase = 0;
  imports.env.table = new WebAssembly.Table({ initial: 4, element: "anyfunc" });

  /* add all the avaliable opengl functions to the imports table */
  gl_context = canvas.getContext("webgl2");
  if (gl_context === null) {
    alert("WebGL unsupported");
    return;
  }

  WebAssembly.instantiate(bytes, imports).then((w) => {
    wasm = w;
    console.log(w);
    wasi.initialize(w.instance);
    wasi.start(w.instance);
  });
}
