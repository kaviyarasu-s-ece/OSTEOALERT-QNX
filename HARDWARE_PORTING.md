# QNX 8 hardware porting checklist

The platform stubs intentionally do not assume Linux device nodes.

## I2C
Identify from your exact QNX 8 Raspberry Pi 4 BSP:
- I2C device/resource-manager path
- installed QNX I2C header and transfer structures
- controller driver startup/buildfile configuration
- combined register-write/repeated-start read support

Then implement the five functions in `include/platform.h` in `src/platform/platform_stub.c`.

Two MPU6050 boards must have distinct I2C addresses. If both are fixed to the same address, use a supported I2C mux or separate bus.

## GPIO quadrature encoder
Use BSP-supported GPIO edge events/interrupt delivery if available. Polling at only 50 Hz can miss quadrature transitions. Confirm the GPIO API, device path, pin numbering, voltage levels and edge notification support, then implement the encoder platform functions.

## Real-time scheduling
The sample uses POSIX threads and absolute monotonic sleeps. Add explicit thread priorities only after confirming permissions and measuring deadlines/jitter on the target.

## AI
Integrate a model format/runtime supported by the actual QNX image and CPU architecture. Until then the inference adapter correctly reports MODEL_NOT_CONFIGURED.

## Security
The HTTP endpoint is a development example. Add authentication, TLS and network restrictions before deployment. Do not expose patient-identifying data.
