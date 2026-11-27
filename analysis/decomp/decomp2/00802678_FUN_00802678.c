// 00802678 FUN_00802678 size=186

undefined4 FUN_00802678(undefined4 *param_1,uint param_2)

{
  char cVar1;
  undefined4 uVar2;
  uint *puVar3;
  uint uVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  
  if ((DAT_008c55c0 == '\0') && (cVar1 = FUN_00801a7c(), cVar1 == '\0')) {
    return 0;
  }
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if (DAT_008c5049 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_008c55c8);
  }
  uVar2 = FUN_0080249c((int)param_1,param_2);
  if ((char)uVar2 == '\0') {
    puVar3 = FUN_00802168(param_2);
    uVar4 = (param_1[-1] & 0x7ffffffc) - 4;
    if ((int)param_2 < (int)uVar4) {
      uVar4 = param_2;
    }
    if (puVar3 != (uint *)0x0) {
      FUN_00802944(param_1,puVar3,uVar4);
      FUN_008022f8((int)param_1);
    }
  }
  uVar2 = 0;
  *in_FS_OFFSET = uStack_20;
  if (DAT_008c5049 != '\0') {
    uStack_20 = 0x802728;
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_008c55c8);
  }
  return uVar2;
}

