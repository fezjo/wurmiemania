// 00820018 FUN_00820018 size=191

void FUN_00820018(int param_1,int *param_2)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  uint uVar5;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_2c;
  undefined1 *puStack_28;
  undefined1 *puStack_24;
  
  puStack_24 = (undefined1 *)0x820031;
  iVar2 = FUN_00803dc4(*param_2);
  puStack_24 = (undefined1 *)0x820036;
  iVar2 = FUN_008154c4(iVar2);
  iVar2 = (int)*(short *)(iVar2 + 8);
  if (iVar2 < 1) {
    puStack_24 = (undefined1 *)0x8200d7;
    (**(code **)(*param_2 + 4))(param_2,param_1);
    return;
  }
  puStack_24 = (undefined1 *)0x820052;
  puVar3 = (undefined4 *)FUN_0080273c(iVar2 << 2);
  puStack_28 = &LAB_008200c5;
  uStack_2c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_2c;
  puStack_24 = (undefined1 *)((int)register0x00000010 + -4);
  iVar4 = FUN_00803dc4(*param_2);
  FUN_008156c8(iVar4,puVar3);
  if (-1 < iVar2 + -1) {
    iVar4 = 0;
    do {
      puVar1 = (undefined4 *)puVar3[iVar4];
      if (puVar1 == (undefined4 *)0x0) break;
      uVar5 = FUN_0081571c(param_2,(int)puVar1);
      if ((char)uVar5 != '\0') {
        FUN_008210ac(param_1,param_2,puVar1);
      }
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  *in_FS_OFFSET = uStack_2c;
  puStack_24 = (undefined1 *)0x8200cc;
  puStack_28 = (undefined1 *)0x8200c4;
  FUN_0080275c((int)puVar3);
  return;
}

