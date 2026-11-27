// 0085dd8c FUN_0085dd8c size=26

bool FUN_0085dd8c(int param_1,int param_2)

{
  if (param_2 - 1U < 0xff) {
    return (*(byte *)(param_1 + 0x2040 + param_2) & 0x80) != 0;
  }
  return false;
}

