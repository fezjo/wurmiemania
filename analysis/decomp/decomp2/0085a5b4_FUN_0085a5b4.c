// 0085a5b4 FUN_0085a5b4 size=154

void FUN_0085a5b4(LPCSTR param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  char cVar1;
  LPCSTR pCVar2;
  LONG LVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  undefined *local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (undefined *)0x0;
  puStack_1c = &LAB_0085a64e;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  local_8 = 0;
  if (param_1 != (LPCSTR)0x0) {
    while (pCVar2 = param_1, *param_1 != '\0') {
      for (; ((cVar1 = *pCVar2, cVar1 != '\0' && (cVar1 != '\n')) && (cVar1 != '\r'));
          pCVar2 = (LPCSTR)FUN_0080cf98(pCVar2)) {
      }
      FUN_00804a24((int *)&local_c,(undefined4 *)param_1,(int)pCVar2 - (int)param_1);
      LVar3 = FUN_00825b48(*(int **)(*(int *)(*(int *)(param_4 + -4) + 0x84) + 0x208),local_c);
      if (local_8 < LVar3) {
        local_8 = LVar3;
      }
      param_1 = pCVar2;
      if (*pCVar2 == '\r') {
        param_1 = pCVar2 + 1;
      }
      if (*param_1 == '\n') {
        param_1 = param_1 + 1;
      }
    }
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0085a655;
  puStack_1c = (undefined1 *)0x85a64d;
  FUN_00804934((int *)&local_c);
  return;
}

