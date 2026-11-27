// 008186b4 FUN_008186b4 size=129

int FUN_008186b4(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  
  puStack_1c = (undefined1 *)0x8186d1;
  FUN_00818444(DAT_008c585c);
  puStack_20 = &LAB_0081872b;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  iVar2 = *(int *)(*(int *)(param_1 + 4) + 8);
  if (-1 < iVar2 + -1) {
    iVar3 = 0;
    puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
    do {
      iVar1 = FUN_00819334(*(undefined4 **)(param_1 + 4),iVar3);
      iVar1 = FUN_00817f20(iVar1,param_2);
      if (iVar1 != 0) {
        FUN_008043fc();
        return iVar1;
      }
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = (undefined1 *)0x818732;
  puStack_20 = (undefined1 *)0x81872a;
  iVar2 = FUN_008184fc(DAT_008c585c);
  return iVar2;
}

