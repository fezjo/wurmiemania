// 0086dfac FUN_0086dfac size=306

void FUN_0086dfac(int *param_1)

{
  char cVar1;
  int iVar2;
  int *piVar3;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  int *local_c;
  undefined1 local_8 [4];
  
  if (DAT_008c86c8 == param_1) {
    local_c = (int *)0x0;
  }
  else {
    local_c = DAT_008c86c8;
    if (DAT_008c86c8 != (int *)0x0) {
      puStack_1c = (undefined1 *)0x86dfd8;
      FUN_0086e210(DAT_008c86c8);
    }
  }
  puStack_1c = (undefined1 *)0x86dfe7;
  FUN_0086e0fc(param_1);
  puStack_20 = &LAB_0086e0de;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  puStack_1c = local_8 + 4;
  iVar2 = FUN_0086e330((int)param_1);
  if (iVar2 == 0) {
    iVar2 = *(int *)(param_1[0xd] + 8) + -1;
    if (-1 < iVar2) {
      do {
        piVar3 = (int *)FUN_00819334((undefined4 *)param_1[0xd],iVar2);
        FUN_0086e56c(piVar3);
        iVar2 = iVar2 + -1;
      } while (iVar2 != -1);
    }
  }
  else {
    iVar4 = *(int *)(param_1[0xd] + 8) + -1;
    if (-1 < iVar4) {
      do {
        piVar3 = (int *)FUN_00819334((undefined4 *)param_1[0xd],iVar4);
        cVar1 = (**(code **)*piVar3)();
        if (cVar1 == '\0') {
          FUN_0086e56c(piVar3);
        }
        else {
          FUN_00819188(*(int **)(iVar2 + 0x34),(int)piVar3);
          piVar3[1] = iVar2;
        }
        iVar4 = iVar4 + -1;
      } while (iVar4 != -1);
    }
  }
  (**(code **)(*(int *)param_1[0xd] + 8))();
  FUN_0086e8d4(param_1[10]);
  FUN_008194d0((int *)param_1[0xc],(int)param_1);
  FUN_0086de98((int)param_1);
  (**(code **)(*(int *)param_1[0xc] + 8))();
  FUN_0086dd48(param_1,'\0');
  FUN_00803d80(param_1,extraout_EDX,extraout_ECX);
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0086e0e5;
  if (local_c != (int *)0x0) {
    puStack_20 = (undefined1 *)0x86e0dd;
    FUN_0086e0fc(local_c);
  }
  return;
}

