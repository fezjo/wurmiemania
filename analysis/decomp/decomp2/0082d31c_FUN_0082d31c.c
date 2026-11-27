// 0082d31c FUN_0082d31c size=257

void FUN_0082d31c(int *param_1,int *param_2,int *param_3)

{
  int *piVar1;
  undefined4 uVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  int *local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (int *)0x0;
  local_10 = (int *)0x0;
  puStack_24 = &LAB_0082d41d;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  local_8 = param_3;
  piVar1 = FUN_0082d26c((int *)PTR_LAB_0082cf8c,'\x01',param_2);
  piVar1[2] = param_1[7];
  FUN_0082c3e0((int *)param_1[4],((int *)param_1[4])[2],(int)piVar1);
  (**(code **)(*param_2 + 0x24))(param_2,piVar1[2]);
  FUN_008062d4((int *)&local_c);
  uVar2 = FUN_0080dea8(param_2);
  if ((char)uVar2 != '\0') {
    piVar1 = FUN_0082d26c((int *)PTR_LAB_0082cf8c,'\x01',local_c);
    piVar1[2] = param_1[7];
    FUN_0082c3e0((int *)param_1[5],((int *)param_1[5])[2],(int)piVar1);
  }
  FUN_008062d4((int *)&local_10);
  uVar2 = FUN_0080dea8(param_2);
  if ((char)uVar2 != '\0') {
    piVar1 = FUN_0082d26c((int *)PTR_LAB_0082cf8c,'\x01',local_10);
    piVar1[2] = param_1[7];
    FUN_0082c3e0((int *)param_1[6],((int *)param_1[6])[2],(int)piVar1);
  }
  param_1[7] = param_1[7] + 1;
  if (param_1 != (int *)0x0) {
    param_1 = param_1 + 2;
  }
  FUN_00806318(local_8,param_1);
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_0082d424;
  puStack_24 = (undefined1 *)0x82d414;
  FUN_008062d4((int *)&local_10);
  puStack_24 = (undefined1 *)0x82d41c;
  FUN_008062d4((int *)&local_c);
  return;
}

