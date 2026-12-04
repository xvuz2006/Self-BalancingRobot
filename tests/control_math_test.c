#include <assert.h>
#include <stdint.h>
#include "control_math.h"

int main(void)
{
  int16_t left;
  int16_t right;

  assert(Encoder_Delta(100, 105) == 5);
  assert(Encoder_Delta(105, 100) == -5);
  assert(Encoder_Delta(65535, 0) == 1);
  assert(Encoder_Delta(0, 65535) == -1);

  Control_Mix(100, 0, 4999, &left, &right);
  assert(left == 100 && right == 100);
  Control_Mix(100, 25, 4999, &left, &right);
  assert(left == 125 && right == 75);
  Control_Mix(4990, 100, 4999, &left, &right);
  assert(left == 4999 && right == 4890);
  Control_Mix(-5000, 0, 4999, &left, &right);
  assert(left == -4999 && right == -4999);
  return 0;
}
