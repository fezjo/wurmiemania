// 008615cc FUN_008615cc size=133

void FUN_008615cc(void)

{
  uint uVar1;
  float10 in_ST0;
  float in_stack_00000004;
  float in_stack_00000008;
  
  if ((in_stack_00000004 != DAT_008c33d8) &&
     ((in_stack_00000008 != DAT_008c33d8 || (in_stack_00000004 <= DAT_008c33d8)))) {
    FUN_008617e4();
    if (in_ST0 == (float10)in_stack_00000004) {
      uVar1 = FUN_00861854();
      FUN_00861654(uVar1);
    }
    else {
      log2((float10)in_stack_00000008);
      FUN_00802b2c();
    }
  }
  return;
}

