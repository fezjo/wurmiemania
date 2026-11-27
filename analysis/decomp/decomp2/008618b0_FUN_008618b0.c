// 008618b0 FUN_008618b0 size=42

void FUN_008618b0(void)

{
  float10 fVar1;
  float in_stack_00000004;
  float in_stack_00000008;
  float in_stack_0000000c;
  
  fVar1 = (float10)in_stack_0000000c;
  if (((float10)in_stack_00000008 <= fVar1) && (fVar1 <= (float10)in_stack_00000004)) {
    return;
  }
  ffree(fVar1);
  return;
}

