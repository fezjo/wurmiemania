// 0085c800 FUN_0085c800 size=104

void FUN_0085c800(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  
  puStack_14 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_18 = &LAB_0085c868;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  FUN_0085d078(param_1);
  FUN_0085c4d8(*(int *)(param_1 + 0x4c));
  FUN_0085c4d8(*(int *)(param_1 + 0x50));
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_0085c86f;
  puStack_18 = (undefined1 *)0x85c84a;
  iVar1 = FUN_0085cd38(param_1);
  if (-1 < iVar1 + -1) {
    iVar3 = 0;
    do {
      puStack_18 = (undefined1 *)0x85c85e;
      iVar2 = FUN_0085cd40(param_1,iVar3);
      puStack_18 = (undefined1 *)0x85c863;
      FUN_0085c800(iVar2);
      iVar3 = iVar3 + 1;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  return;
}

