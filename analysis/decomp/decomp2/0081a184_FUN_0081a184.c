// 0081a184 FUN_0081a184 size=260

void FUN_0081a184(int *param_1,int *param_2)

{
  undefined4 *puVar1;
  int *piVar2;
  int iVar3;
  undefined4 *puVar4;
  int iVar5;
  int *piVar6;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  
  puStack_24 = (undefined1 *)0x81a1a1;
  FUN_00804988(param_2,(undefined4 *)param_1[5]);
  puStack_24 = (undefined1 *)0x81a1ad;
  piVar2 = (int *)FUN_00803d80(param_1,extraout_EDX,extraout_ECX);
  if ((*param_2 == 0) && (piVar2 != (int *)0x0)) {
    puStack_24 = (undefined1 *)0x81a1d0;
    iVar3 = FUN_00803dc4(*piVar2);
    if (iVar3 != 0) {
      puStack_24 = (undefined1 *)0x81a1e2;
      iVar3 = FUN_00803dc4(*piVar2);
      puStack_24 = (undefined1 *)0x81a1e7;
      iVar3 = FUN_008154c4(iVar3);
      if ((iVar3 != 0) && (*(short *)(iVar3 + 8) != 0)) {
        puStack_24 = (undefined1 *)0x81a208;
        puVar4 = (undefined4 *)FUN_0080273c((int)*(short *)(iVar3 + 8) << 2);
        puStack_28 = &LAB_0081a281;
        uStack_2c = *in_FS_OFFSET;
        *in_FS_OFFSET = &uStack_2c;
        puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
        iVar5 = FUN_00803dc4(*piVar2);
        FUN_008156c8(iVar5,puVar4);
        iVar3 = (int)*(short *)(iVar3 + 8);
        if (-1 < iVar3 + -1) {
          iVar5 = 0;
          do {
            puVar1 = (undefined4 *)puVar4[iVar5];
            if (**(char **)*puVar1 == '\a') {
              piVar6 = (int *)FUN_0081574c(piVar2,(undefined4 *)puVar4[iVar5]);
              if (piVar6 == param_1) {
                FUN_00804b98(param_1 + 5,(byte *)((int)puVar1 + 0x1a));
              }
            }
            iVar5 = iVar5 + 1;
            iVar3 = iVar3 + -1;
          } while (iVar3 != 0);
        }
        *in_FS_OFFSET = uStack_2c;
        puStack_24 = &DAT_0081a288;
        puStack_28 = (undefined1 *)0x81a280;
        FUN_0080275c((int)puVar4);
        return;
      }
    }
  }
  return;
}

