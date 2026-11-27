// 0081ea30 FUN_0081ea30 size=173

void FUN_0081ea30(int param_1,int *param_2)

{
  char cVar1;
  uint uVar2;
  uint extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  BSTR local_c;
  undefined4 local_8;
  
  puStack_18 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = (LPCWSTR)0x0;
  puStack_1c = &LAB_0081eadd;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  cVar1 = FUN_0081d170(param_1,param_2,0);
  if ((cVar1 == '\x12') || (cVar1 == '\x14')) {
    FUN_0081eaec(param_1,&local_c,extraout_ECX);
    FUN_00804bbc(param_2,local_c);
  }
  else {
    local_8 = 0;
    uVar2 = FUN_0081ebd0(param_1,extraout_EDX,extraout_ECX);
    if ((char)uVar2 == '\x06') {
      FUN_0081d194(param_1,&local_8,1);
    }
    else if ((char)uVar2 == '\f') {
      FUN_0081d194(param_1,&local_8,4);
    }
    else {
      FUN_0081cc6c();
    }
    FUN_00804f80(param_2,local_8);
    FUN_0081d194(param_1,(undefined4 *)*param_2,local_8);
  }
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_0081eae4;
  puStack_1c = (undefined1 *)0x81eadc;
  FUN_00805040(&local_c);
  return;
}

