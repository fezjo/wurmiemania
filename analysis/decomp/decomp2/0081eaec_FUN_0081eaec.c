// 0081eaec FUN_0081eaec size=215

void FUN_0081eaec(int param_1,BSTR *param_2,uint param_3)

{
  char cVar1;
  uint uVar2;
  uint extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  LPCSTR local_10;
  undefined4 *local_c;
  undefined4 local_8;
  
  puStack_1c = (undefined1 *)((int)register0x00000010 + -4);
  local_8 = 0;
  local_c = (undefined4 *)0x0;
  local_10 = (LPCSTR)0x0;
  puStack_20 = &LAB_0081ebc3;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  cVar1 = FUN_0081d170(param_1,param_2,param_3);
  if ((cVar1 == '\x06') || (cVar1 == '\f')) {
    FUN_0081ea30(param_1,(int *)&local_10);
    FUN_0080518c((BSTR)param_2,local_10);
  }
  else {
    local_8 = 0;
    uVar2 = FUN_0081ebd0(param_1,extraout_EDX,extraout_ECX);
    if ((char)uVar2 == '\x12') {
      FUN_0081d194(param_1,&local_8,4);
      FUN_00805288((int *)param_2,local_8);
      FUN_0081d194(param_1,(undefined4 *)*param_2,local_8 * 2);
    }
    else if ((char)uVar2 == '\x14') {
      FUN_0081d194(param_1,&local_8,4);
      FUN_00804f80((int *)&local_c,local_8);
      FUN_0081d194(param_1,local_c,local_8);
      FUN_008066a4((undefined *)local_c,param_2);
    }
    else {
      FUN_0081cc6c();
    }
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0081ebca;
  puStack_20 = (undefined1 *)0x81ebba;
  FUN_00804934((int *)&local_10);
  puStack_20 = (undefined1 *)0x81ebc2;
  FUN_00804934((int *)&local_c);
  return;
}

