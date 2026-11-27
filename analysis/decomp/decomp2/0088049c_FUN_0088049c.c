// 0088049c FUN_0088049c size=325

void FUN_0088049c(int *param_1,int param_2,undefined1 param_3,char param_4)

{
  undefined1 uVar1;
  int *piVar2;
  bool bVar3;
  undefined1 *puVar4;
  int iVar5;
  int iVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  if (*(char *)((int)param_1 + 0x95) != '\0') {
    return;
  }
  *(undefined1 *)((int)param_1 + 0x95) = 1;
  puStack_20 = &LAB_008805d8;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  iVar6 = param_1[0x24];
  puVar4 = (undefined1 *)((int)register0x00000010 + -4);
  if ((iVar6 != 0) &&
     (puVar4 = (undefined1 *)((int)register0x00000010 + -4), (*(byte *)(param_1 + 0x25) & 1) != 0))
  {
    iVar5 = FUN_0087ec28((int *)param_1[0x24]);
    puVar4 = puStack_1c;
    if (0 < *(int *)(iVar5 + 0xc)) {
      bVar3 = true;
      goto LAB_0088050c;
    }
  }
  puStack_1c = puVar4;
  bVar3 = false;
LAB_0088050c:
  if ((iVar6 != 0) && ((*(byte *)(param_1 + 0x25) & 2) != 0)) {
    uVar1 = *(undefined1 *)(param_2 + 0xf9);
    *(undefined1 *)(param_2 + 0xf9) = 1;
    if ((*(byte *)(param_1 + 0x25) & 4) != 0) {
      FUN_0087ea78(param_1[0x24]);
      glMultMatrixf();
    }
    piVar2 = (int *)param_1[0x24];
    iVar6 = FUN_0087d104((int)piVar2);
    (**(code **)(*piVar2 + 0x68))(piVar2,param_2,param_3,0 < iVar6);
    *(undefined1 *)(param_2 + 0xf9) = uVar1;
  }
  if (param_4 != '\0') {
    iVar6 = FUN_0087d104((int)param_1);
    if (0 < iVar6) {
      iVar6 = param_2;
      iVar5 = FUN_0087d104((int)param_1);
      (**(code **)(*param_1 + 0x6c))(param_1,0,iVar5 + -1,iVar6);
    }
  }
  if (bVar3) {
    iVar6 = FUN_0087ec28((int *)param_1[0x24]);
    FUN_0087f1fc(iVar6,*(int *)(param_1[0x17] + 0x4c),param_2);
  }
  *in_FS_OFFSET = uStack_24;
  *(undefined1 *)((int)param_1 + 0x95) = 0;
  return;
}

