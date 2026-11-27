// 008445b4 FUN_008445b4 size=124

void FUN_008445b4(int param_1)

{
  int iVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar2;
  undefined4 extraout_ECX_01;
  int iVar3;
  
  FUN_008450b4(DAT_008c5b3c,(HWND)0x0);
  FUN_00844668(param_1);
  ReleaseDC(*(HWND *)(param_1 + 0x5c),*(HDC *)(param_1 + 0x58));
  iVar1 = *(int *)(param_1 + 0x60);
  if (*(char *)(*(int *)(iVar1 + 0x14) + 0x10) == '\x01') {
    iVar3 = (int)*(uint *)(param_1 + 0xc) >> 1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + (uint)((*(uint *)(param_1 + 0xc) & 1) != 0);
    }
    FUN_00842af8(iVar1,iVar3 + *(int *)(param_1 + 0x54));
    uVar2 = extraout_ECX;
  }
  else {
    iVar3 = (int)*(uint *)(param_1 + 0xc) >> 1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + (uint)((*(uint *)(param_1 + 0xc) & 1) != 0);
    }
    FUN_00842af8(iVar1,iVar3 + *(int *)(param_1 + 0x50));
    uVar2 = extraout_ECX_00;
  }
  FUN_008444e0(param_1,*(int *)(*(int *)(param_1 + 0x60) + 0x14),uVar2);
  FUN_00842e84(param_1,*(int *)(*(int *)(param_1 + 0x60) + 0x14),extraout_ECX_01);
  *(undefined4 *)(param_1 + 0x60) = 0;
  return;
}

