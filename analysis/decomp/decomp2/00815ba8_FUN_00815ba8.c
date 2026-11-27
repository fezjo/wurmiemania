// 00815ba8 FUN_00815ba8 size=198

void FUN_00815ba8(int *param_1,undefined4 *param_2,LPCWSTR param_3)

{
  char cVar1;
  code *pcVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  LPCSTR local_10;
  code *local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_10 = (LPCSTR)0x0;
  puStack_24 = &LAB_00815c6e;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  cVar1 = **(char **)*param_2;
  if ((cVar1 == '\x05') || (cVar1 == '\n')) {
    FUN_00804bbc((int *)&local_10,param_3);
    FUN_00815a94(param_1,param_2,local_10);
  }
  else if (cVar1 == '\v') {
    pcVar2 = (code *)param_2[2];
    if (((uint)pcVar2 & 0xff000000) == 0xff000000) {
      puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_0080507c((BSTR *)(((uint)pcVar2 & 0xffffff) + (int)param_1),param_3);
    }
    else {
      if (((uint)pcVar2 & 0xff000000) == 0xfe000000) {
        local_c = *(code **)(*param_1 + (int)(short)pcVar2);
      }
      else {
        local_c = pcVar2;
      }
      local_8 = param_1;
      if (param_2[4] == -0x80000000) {
        puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
        (*local_c)(param_1,param_3);
      }
      else {
        puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
        (*local_c)(param_1,param_2[4],param_3);
      }
    }
  }
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_00815c75;
  puStack_24 = (undefined1 *)0x815c6d;
  FUN_00804934((int *)&local_10);
  return;
}

