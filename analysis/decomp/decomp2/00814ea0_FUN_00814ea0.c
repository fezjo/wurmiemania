// 00814ea0 FUN_00814ea0 size=72

void FUN_00814ea0(int param_1,undefined4 param_2,undefined2 *param_3,undefined4 param_4)

{
  int iVar1;
  int *local_c;
  undefined4 local_8;
  
  local_8 = param_2;
  if (((short)param_4 == *(short *)(param_1 + 4)) ||
     (iVar1 = FUN_00815094(CONCAT22((short)((uint)param_1 >> 0x10),*param_3),&local_c),
     (char)iVar1 == '\0')) {
    FUN_00815014();
    return;
  }
  (**(code **)(*local_c + 0x1c))(local_c,local_8,param_3,param_4);
  return;
}

