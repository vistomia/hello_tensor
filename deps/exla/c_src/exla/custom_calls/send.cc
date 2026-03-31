#include <iostream>
#include <algorithm> // std::copy
#include "xla/ffi/api/ffi.h"
#include "xla/ffi/ffi_api.h"

namespace ffi = xla::ffi;

ffi::Error send_call(ffi::AnyBuffer input, ffi::Result<ffi::AnyBuffer> output) {
  size_t length = input.element_count();
  
  // Transforma o ponteiro em ponteiro de float
  const float* input_data = reinterpret_cast<const float*>(input.untyped_data());

  // Imprime o Tensor
  std::cout << "[" << length << "][ ";
  for (size_t i = 0; i < length; ++i) {
    std::cout << input_data[i] << " ";
  }
  std::cout << "]\n\rOlá mundo\n\r";

  // Copia o tensor para o buffer de saída
  float* output_data = reinterpret_cast<float*>(output->untyped_data());
  std::copy(input_data, input_data + length, output_data);

  return ffi::Error::Success();
}

// Bind
XLA_FFI_DEFINE_HANDLER_SYMBOL(
    send_call_handler, send_call,
    ffi::Ffi::Bind().Arg<ffi::AnyBuffer>().Ret<ffi::AnyBuffer>()
);

XLA_FFI_REGISTER_HANDLER(ffi::GetXlaFfiApi(), "send_call", "Host", send_call_handler);
