// 00809af8 FUN_00809af8 size=220

void FUN_00809af8(undefined1 *param_1,undefined4 param_2,char param_3,undefined4 param_4,int param_5
                 ,byte param_6)

{
  int iVar1;
  int extraout_ECX;
  uint uVar2;
  undefined *puVar3;
  undefined1 *puVar4;
  byte bVar5;
  ushort local_30 [12];
  int local_18;
  undefined1 local_12;
  undefined1 local_11;
  undefined4 local_10;
  undefined1 local_a;
  undefined1 local_9;
  undefined1 *local_8;
  
  bVar5 = 0;
  local_9 = DAT_008c5687;
  local_a = DAT_008c5686;
  local_10 = DAT_008c5680;
  local_11 = DAT_008c5684;
  local_12 = DAT_008c5685;
  local_18 = 0;
  iVar1 = 0x13;
  if (param_3 == '\0') {
    iVar1 = param_5;
    if (param_5 < 2) {
      iVar1 = 2;
    }
    if (0x12 < iVar1) {
      iVar1 = 0x12;
    }
  }
  local_8 = param_1;
  FUN_00809dcc(local_30,param_2,param_3);
  puVar4 = local_8;
  if (local_30[0] - 0x7fff < 2) {
    FUN_00809bf7();
    puVar3 = &DAT_00809be8 + local_18 + extraout_ECX * 3;
    for (iVar1 = 3; iVar1 != 0; iVar1 = iVar1 + -1) {
      *puVar4 = *puVar3;
      puVar3 = puVar3 + (uint)bVar5 * -2 + 1;
      puVar4 = puVar4 + (uint)bVar5 * -2 + 1;
    }
  }
  else {
    uVar2 = (uint)param_6;
    if ((param_6 != 1) && ((4 < param_6 || (iVar1 < (short)local_30[0])))) {
      uVar2 = 0;
    }
    (*(code *)(*(int *)((int)&PTR_LAB_00809bd4 + local_18 + uVar2 * 4) + local_18))();
  }
  FUN_00809dc5();
  return;
}

