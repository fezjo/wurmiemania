// 00857e00 FUN_00857e00 size=54

void FUN_00857e00(int param_1,int *param_2)

{
  while( true ) {
    if (param_1 == 0) {
      FUN_00804934(param_2);
      return;
    }
    if (*(int *)(param_1 + 0x80) != 0) break;
    param_1 = *(int *)(param_1 + 0x30);
  }
  FUN_00804988(param_2,*(undefined4 **)(param_1 + 0x80));
  return;
}

