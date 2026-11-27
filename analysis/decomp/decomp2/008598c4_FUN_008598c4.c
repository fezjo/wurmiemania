// 008598c4 FUN_008598c4 size=341

void FUN_008598c4(int param_1,LPCSTR param_2,LPCSTR param_3,UINT param_4)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  undefined4 *in_FS_OFFSET;
  undefined1 auStack_72 [14];
  tagRECT local_58;
  undefined4 local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  undefined4 local_20;
  int local_1c;
  int local_18;
  undefined4 *local_14;
  HWND local_10;
  int local_c;
  int local_8;
  
  local_8 = param_1;
  local_10 = GetActiveWindow();
  local_18 = (**(code **)PTR_DAT_008c3d8c)();
  local_1c = (**(code **)PTR_DAT_008c3d8c)();
  if (local_18 != local_1c) {
    local_48 = 0x28;
    (**(code **)PTR_DAT_008c3cac)();
    GetWindowRect(*(HWND *)(local_8 + 0x30),&local_58);
    iVar2 = local_38 - local_40 >> 1;
    if (iVar2 < 0) {
      iVar2 = iVar2 + (uint)((local_38 - local_40 & 1U) != 0);
    }
    iVar3 = local_3c - local_44 >> 1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + (uint)((local_3c - local_44 & 1U) != 0);
    }
    SetWindowPos(*(HWND *)(local_8 + 0x30),(HWND)0x0,iVar3 + local_44,iVar2 + local_40,0,0,0x1d);
  }
  local_14 = (undefined4 *)FUN_00850624(0);
  local_20 = FUN_00850540();
  uVar1 = FUN_008587c0(local_8);
  if ((char)uVar1 != '\0') {
    param_4 = param_4 | 0x100000;
  }
  uVar1 = *in_FS_OFFSET;
  *in_FS_OFFSET = auStack_72 + -0xe;
  local_c = MessageBoxA(*(HWND *)(local_8 + 0x30),param_2,param_3,param_4);
  *in_FS_OFFSET = uVar1;
  if (local_18 != local_1c) {
    iVar2 = local_58.bottom - local_58.top >> 1;
    if (iVar2 < 0) {
      iVar2 = iVar2 + (uint)((local_58.bottom - local_58.top & 1U) != 0);
    }
    iVar3 = local_58.right - local_58.left >> 1;
    if (iVar3 < 0) {
      iVar3 = iVar3 + (uint)((local_58.right - local_58.left & 1U) != 0);
    }
    SetWindowPos(*(HWND *)(local_8 + 0x30),(HWND)0x0,iVar3 + local_58.left,iVar2 + local_58.top,0,0,
                 0x1d);
  }
  FUN_008506d8(local_14);
  SetActiveWindow(local_10);
  FUN_00850548(local_20);
  return;
}

