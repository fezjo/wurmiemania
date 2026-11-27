// 00881f94 FUN_00881f94 size=56

void FUN_00881f94(char param_1,uint param_2,undefined4 param_3,int param_4)

{
  if (param_1 == '\0') {
    FUN_0086eb18(*(int *)(*(int *)(param_4 + -4) + 0x18),param_2);
    glDisable();
    return;
  }
  FUN_0086eadc(*(int *)(*(int *)(param_4 + -4) + 0x18),param_2);
  glEnable();
  return;
}

