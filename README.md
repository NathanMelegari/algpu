# ALGpu

It's a virtual CPU (vCPU) written in C, focused on creating a CPU with opcodes. It isn't a VM or a container, it's a completely programmable and customizable virtual computing system.

## Example

```bash
#include <algpu/algpu.h>
#include <stdint.h>

int main() {
    algpu_t* cpu = algpu_create();

    uint8_t program[] = {
        OP_LOAD, R0, 5, // Load 5 into R0
        OP_LOAD, R1, 5, // Load 5 into R1
        OP_ADD, R0, R1, // R0 = R0 + R1
        OP_PRINT, R0,   // Print R0
        OP_HALT         // Halt
    };

    algpu_load(cpu, program, sizeof(program));
    algpu_run(cpu);

    algpu_destroy(cpu);
    return 0;
}
```
See 'examples/' for more. 

## Build
```bash
mkdir build && cd build
cmake..
make
```
## Realease

- 8-bits processing

## License

- Core: GNU AGPLv3
- Examples: GNU GPLv3
