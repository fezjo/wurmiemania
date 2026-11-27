// 0082d968 FUN_0082d968 size=243

void FUN_0082d968(int param_1,undefined4 param_2,undefined4 *param_3)

{
  undefined1 *puVar1;
  char cVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  int *local_1c;
  int *local_18;
  int *local_14;
  int local_10;
  undefined4 *local_c;
  undefined4 local_8;
  
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  local_1c = (int *)0x0;
  local_18 = (int *)0x0;
  local_14 = (int *)0x0;
  puStack_30 = &LAB_0082da5b;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puVar1 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = param_3;
  local_8 = param_2;
  if (param_3 != (undefined4 *)0x0) {
    FUN_00804988((int *)(param_1 + 0x24),param_3);
    puVar1 = puStack_2c;
  }
  puStack_2c = puVar1;
  iVar5 = *(int *)(*(int *)(param_1 + 0x14) + 8);
  if (iVar5 == 0) {
    piVar3 = FUN_0080c468((int *)PTR_DAT_0082cf28,'\x01',&PTR_DAT_0082d180);
    FUN_00804350((int)piVar3);
  }
  else if (-1 < iVar5 + -1) {
    local_10 = 0;
    do {
      iVar4 = FUN_0082c3cc(*(undefined4 **)(param_1 + 0x14),local_10);
      FUN_008062ec((int *)&local_14,*(int **)(iVar4 + 4));
      FUN_00806318((int *)&local_18,local_14);
      cVar2 = (**(code **)(*local_18 + 0x38))(local_18,local_8,local_c);
      if (cVar2 != '\0') {
        FUN_00806318((int *)&local_1c,local_14);
        (**(code **)(*local_1c + 0x3c))(local_1c,local_8,local_c);
        break;
      }
      local_10 = local_10 + 1;
      iVar5 = iVar5 + -1;
    } while (iVar5 != 0);
  }
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_0082da62;
  puStack_30 = (undefined1 *)0x82da52;
  FUN_008053e8((int *)&local_1c,PTR_DAT_0082ce74,2);
  puStack_30 = (undefined1 *)0x82da5a;
  FUN_008062d4((int *)&local_14);
  return;
}

