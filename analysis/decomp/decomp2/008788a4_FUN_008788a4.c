// 008788a4 FUN_008788a4 size=57

void FUN_008788a4(int param_1,uint *param_2)

{
  undefined1 in_ZF;
  
  FUN_00804d40(param_2,*(uint **)(param_1 + 0x68));
  if (!(bool)in_ZF) {
    if (*(int *)(param_1 + 0x74) != 0) {
      FUN_008784e8(*(int *)(param_1 + 0x74),param_1);
      *(undefined4 *)(param_1 + 0x74) = 0;
    }
    FUN_00804988((int *)(param_1 + 0x68),param_2);
    FUN_008784f4(param_1);
  }
  return;
}

