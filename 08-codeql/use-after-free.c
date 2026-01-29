#include<stdlib.h>
#include<stdint.h>

#define NOINLINE __attribute__((weak)) __attribute__((noinline))

NOINLINE
uint64_t do_stuff(uint64_t p) {
  return p / 3;
}

NOINLINE
uint64_t consume(uint64_t *p, uint64_t condition) {
  if (condition == 42) {
    free(p);
    // programmer forgot to return error code.
  }
  uint64_t result = do_stuff(*p);
  free(p);
  return result;
}

NOINLINE
int main(int argc) {
  uint64_t *p = malloc(sizeof(int));
  return consume(p, argc & 0x1);
}
