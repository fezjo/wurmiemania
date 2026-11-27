// 0087ce38 FUN_0087ce38 size=60

void FUN_0087ce38(int param_1)

{
  undefined4 extraout_ECX;
  
  FUN_00821edc(param_1);
  FUN_0086cdb8(*(int **)(param_1 + 0x44),3,extraout_ECX,0x3f800000);
  if (*(int *)(param_1 + 0x80) != 0) {
    FUN_0086f6b8(*(int *)(param_1 + 0x80));
  }
  if (*(int *)(param_1 + 0x84) != 0) {
    FUN_0086f6b8(*(int *)(param_1 + 0x84));
  }
  return;
}

