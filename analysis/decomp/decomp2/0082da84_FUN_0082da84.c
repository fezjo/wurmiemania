// 0082da84 FUN_0082da84 size=219

void FUN_0082da84(int param_1,undefined4 param_2,undefined4 *param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  int *local_14;
  int *local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (int *)0x0;
  local_10 = (int *)0x0;
  local_14 = (int *)0x0;
  puStack_28 = &LAB_0082db5f;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = param_2;
  if (param_3 != (undefined4 *)0x0) {
    FUN_00804988((int *)(param_1 + 0x24),param_3);
    puVar1 = puStack_24;
  }
  puStack_24 = puVar1;
  iVar5 = *(int *)(*(int *)(param_1 + 0x14) + 8);
  if (iVar5 == 0) {
    piVar3 = FUN_0080c468((int *)PTR_DAT_0082cf28,'\x01',&PTR_DAT_0082d188);
    FUN_00804350((int)piVar3);
  }
  else if (-1 < iVar5 + -1) {
    iVar6 = 0;
    do {
      iVar4 = FUN_0082c3cc(*(undefined4 **)(param_1 + 0x14),iVar6);
      FUN_008062ec((int *)&local_c,*(int **)(iVar4 + 4));
      FUN_00806318((int *)&local_10,local_c);
      cVar2 = (**(code **)(*local_10 + 0x30))(local_10,local_8);
      if (cVar2 != '\0') {
        FUN_00806318((int *)&local_14,local_c);
        (**(code **)(*local_14 + 0x34))(local_14,local_8);
        break;
      }
      iVar6 = iVar6 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = &LAB_0082db66;
  puStack_28 = (undefined1 *)0x82db56;
  FUN_008053e8((int *)&local_14,PTR_DAT_0082ce74,2);
  puStack_28 = (undefined1 *)0x82db5e;
  FUN_008062d4((int *)&local_c);
  return;
}

