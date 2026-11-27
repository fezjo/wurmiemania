// 008218ec FUN_008218ec size=325

void FUN_008218ec(DWORD param_1)

{
  DWORD DVar1;
  int iVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_5c;
  undefined1 *puStackY_58;
  undefined1 *puStackY_54;
  undefined4 uStackY_50;
  undefined4 uStack_44;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  DWORD local_18;
  undefined1 local_14;
  int *local_10;
  int *local_c;
  char local_5;
  
  DVar1 = GetCurrentThreadId();
  if (DVar1 != *(DWORD *)PTR_DAT_008c4100) {
    local_18 = GetCurrentThreadId();
    local_14 = 0;
    iVar2 = FUN_0080c4a4((int)PTR_DAT_0081782c,'\x01',(undefined4 *)PTR_PTR_008c3eb4,0,&local_18);
    FUN_00804350(iVar2);
  }
  if ((int)param_1 < 1) {
    FUN_008218c4();
  }
  else {
    FUN_008218d0(param_1);
  }
  local_10 = (int *)0x0;
  puStack_34 = (undefined1 *)0x821950;
  EnterCriticalSection((LPCRITICAL_SECTION)&DAT_008c5868);
  puStack_34 = &LAB_00821a7a;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  uStack_44 = 0x82196c;
  local_10 = (int *)InterlockedExchange((LONG *)&DAT_008c24c0,(LONG)local_10);
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  if ((local_10 == (int *)0x0) || (local_10[2] < 1)) {
    local_5 = '\0';
  }
  else {
    local_5 = '\x01';
  }
  if ((local_5 == '\0') || (local_10[2] < 1)) {
    *in_FS_OFFSET = uStack_44;
    FUN_00803b84(local_10);
    return;
  }
  local_c = (int *)FUN_00819334(local_10,0);
  FUN_008191d4(local_10,0);
  LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_008c5868);
  uStackY_50 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_50;
  puStackY_58 = &LAB_008219f6;
  uStackY_5c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_5c;
  puStackY_54 = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*local_c + 8))(*(undefined4 *)(*local_c + 0xc));
  *in_FS_OFFSET = uStackY_5c;
  *in_FS_OFFSET = uStackY_50;
  uStackY_50 = 0x821a24;
  EnterCriticalSection((LPCRITICAL_SECTION)&DAT_008c5868);
  return;
}

