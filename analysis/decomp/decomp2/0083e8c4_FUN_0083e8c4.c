// 0083e8c4 FUN_0083e8c4 size=340

void FUN_0083e8c4(int *param_1,HDC param_2,int param_3,int param_4)

{
  HWND pHVar1;
  uint uVar2;
  int *piVar3;
  UINT grfFlags;
  int iVar4;
  tagRECT local_24;
  int local_14;
  int local_10;
  UINT local_c;
  int local_8;
  
  *(ushort *)(param_1 + 0x15) = *(ushort *)(param_1 + 0x15) | 0x80;
  local_10 = SaveDC(param_2);
  FUN_008389f8(param_2,param_3,param_4);
  IntersectClipRect(param_2,0,0,param_1[0x12],param_1[0x13]);
  grfFlags = 0;
  local_c = 0;
  iVar4 = -0x14;
  pHVar1 = (HWND)FUN_00840888(param_1);
  uVar2 = GetWindowLongA(pHVar1,iVar4);
  if ((uVar2 & 0x200) == 0) {
    iVar4 = -0x10;
    pHVar1 = (HWND)FUN_00840888(param_1);
    uVar2 = GetWindowLongA(pHVar1,iVar4);
    if ((uVar2 & 0x800000) != 0) {
      local_c = 3;
      grfFlags = 0xa00f;
    }
  }
  else {
    local_c = 10;
    grfFlags = 0x200f;
  }
  if (grfFlags != 0) {
    SetRect(&local_24,0,0,param_1[0x12],param_1[0x13]);
    DrawEdge(param_2,&local_24,local_c,grfFlags);
    FUN_008389f8(param_2,local_24.left,local_24.top);
    IntersectClipRect(param_2,0,0,local_24.right - local_24.left,local_24.bottom - local_24.top);
  }
  FUN_0083b254((int)param_1,0x14,param_2,0);
  FUN_0083b254((int)param_1,0xf,param_2,0);
  if ((param_1[0x67] != 0) && (iVar4 = *(int *)(param_1[0x67] + 8), -1 < iVar4 + -1)) {
    local_8 = 0;
    local_14 = iVar4;
    do {
      piVar3 = (int *)FUN_00819334((undefined4 *)param_1[0x67],local_8);
      if (*(char *)((int)piVar3 + 0x57) != '\0') {
        FUN_0083e8c4(piVar3,param_2,piVar3[0x10],piVar3[0x11]);
      }
      local_8 = local_8 + 1;
      local_14 = local_14 + -1;
    } while (local_14 != 0);
  }
  RestoreDC(param_2,local_10);
  *(ushort *)(param_1 + 0x15) = *(ushort *)(param_1 + 0x15) & 0xff7f;
  return;
}

