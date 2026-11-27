// 00850624 FUN_00850624 size=138

void FUN_00850624(undefined4 param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  DWORD dwThreadId;
  undefined4 *in_FS_OFFSET;
  code *lpfn;
  LPARAM lParam;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 local_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  
  uVar2 = DAT_008c2d6c;
  uVar1 = DAT_008c2d60;
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  DAT_008c2d6c = 0;
  puStack_24 = &LAB_008506c7;
  local_28 = *in_FS_OFFSET;
  DAT_008c2d60 = param_1;
  *in_FS_OFFSET = &local_28;
  puStack_30 = &LAB_00850690;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  lParam = 0;
  lpfn = FUN_008505d4;
  dwThreadId = GetCurrentThreadId();
  EnumThreadWindows(dwThreadId,lpfn,lParam);
  *in_FS_OFFSET = uStack_34;
  *in_FS_OFFSET = local_28;
  DAT_008c2d6c = uVar2;
  DAT_008c2d60 = uVar1;
  return;
}

