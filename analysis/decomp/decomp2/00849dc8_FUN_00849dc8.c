// 00849dc8 FUN_00849dc8 size=111

void FUN_00849dc8(int param_1)

{
  undefined4 uVar1;
  
  if ((*(int **)(param_1 + 0x70) != (int *)0x0) &&
     (uVar1 = FUN_00803d10(*(int **)(param_1 + 0x70),(int)PTR_PTR_00848a1c), (char)uVar1 != '\0')) {
    FUN_0084c664(param_1,'\0');
    FUN_0084cb60(param_1,'\0');
  }
  if (*(int *)(param_1 + 0x70) != 0) {
    FUN_0084d69c(*(int *)(param_1 + 0x70));
  }
  FUN_00849564(&LAB_00849dac,*(int *)(param_1 + 0x68),param_1);
  return;
}

