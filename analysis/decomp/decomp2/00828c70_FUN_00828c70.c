// 00828c70 FUN_00828c70 size=289

void FUN_00828c70(int param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  UINT UVar3;
  undefined4 *in_FS_OFFSET;
  undefined1 auStackY_dc [128];
  undefined4 uVar4;
  ushort local_26 [5];
  undefined2 local_1c;
  undefined2 local_1a;
  ushort local_18;
  ushort local_12;
  HDC local_10;
  UINT local_c;
  LPBYTE local_8;
  
  if (*(int *)(param_1 + 0x28) == 0) {
    return;
  }
  FUN_0080315c((undefined4 *)local_26,0x16,0);
  iVar1 = *(int *)(param_1 + 0x28);
  local_26[0] = 0xcdd7;
  local_26[1] = 0x9ac6;
  local_18 = *(ushort *)(iVar1 + 0x18);
  if (local_18 == 0) {
    local_18 = 0x60;
  }
  iVar2 = MulDiv(*(int *)(iVar1 + 0xc),(uint)local_18,0x9ec);
  local_1c = (undefined2)iVar2;
  iVar2 = MulDiv(*(int *)(iVar1 + 0x10),(uint)local_18,0x9ec);
  local_1a = (undefined2)iVar2;
  local_12 = FUN_00826e28(local_26);
  local_10 = GetDC((HWND)0x0);
  *in_FS_OFFSET = local_26 + -0xb;
  local_c = GetWinMetaFileBits(*(HENHMETAFILE *)(iVar1 + 8),0,(LPBYTE)0x0,8,local_10);
  local_8 = (LPBYTE)FUN_0080273c(local_c);
  uVar4 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStackY_dc + 0x94;
  UVar3 = GetWinMetaFileBits(*(HENHMETAFILE *)(iVar1 + 8),local_c,local_8,8,local_10);
  if (UVar3 < local_c) {
    FUN_00826038();
  }
  FUN_0081bab0(param_2,local_26,0x16);
  FUN_0081bab0(param_2,local_8,local_c);
  *in_FS_OFFSET = uVar4;
  FUN_0080275c((int)local_8);
  return;
}

