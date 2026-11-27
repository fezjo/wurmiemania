// 0086ee34 FUN_0086ee34 size=41

void FUN_0086ee34(int param_1)

{
  byte bVar1;
  
  bVar1 = *(byte *)(param_1 + 0xb8) ^ 1;
  *(byte *)(param_1 + 0xb8) = bVar1;
  if (bVar1 == 0) {
    glFrontFace();
    return;
  }
  glFrontFace();
  return;
}

