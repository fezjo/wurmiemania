// 008441dc FUN_008441dc size=107

void FUN_008441dc(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  int local_c;
  undefined4 local_8;
  
  puStack_14 = (undefined1 *)0x8441ee;
  local_8 = param_1;
  FUN_00804de4(param_1);
  puStack_18 = &LAB_00844247;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = FUN_00804bf4(local_8);
  (**(code **)(**(int **)(param_4 + -4) + 0x10))(*(int **)(param_4 + -4),&local_c,4);
  if (0 < local_c) {
    (**(code **)(**(int **)(param_4 + -4) + 0x10))(*(int **)(param_4 + -4),local_8,local_c);
  }
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0084424e;
  puStack_18 = (undefined1 *)0x844246;
  FUN_00804934(&local_8);
  return;
}

