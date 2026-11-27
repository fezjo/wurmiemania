// 00815ac0 FUN_00815ac0 size=216

void FUN_00815ac0(int *param_1,undefined4 *param_2,BSTR *param_3)

{
  char cVar1;
  code *pcVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  LPCSTR local_14;
  code *local_10;
  int *local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_14 = (LPCSTR)0x0;
  puStack_24 = &LAB_00815b98;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  cVar1 = **(char **)*param_2;
  local_8 = param_3;
  if ((cVar1 == '\x05') || (cVar1 == '\n')) {
    FUN_00815a54(param_1,param_2,(int *)&local_14);
    FUN_0080518c((BSTR)local_8,local_14);
  }
  else if (cVar1 == '\v') {
    pcVar2 = (code *)param_2[1];
    if (((uint)pcVar2 & 0xff000000) == 0xff000000) {
      puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
      FUN_0080507c(param_3,*(OLECHAR **)(((uint)pcVar2 & 0xffffff) + (int)param_1));
    }
    else {
      if (((uint)pcVar2 & 0xff000000) == 0xfe000000) {
        local_10 = *(code **)(*param_1 + (int)(short)pcVar2);
      }
      else {
        local_10 = pcVar2;
      }
      local_c = param_1;
      if (param_2[4] == -0x80000000) {
        puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
        (*local_10)(param_1,param_3);
      }
      else {
        puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
        (*local_10)(param_1,param_2[4],param_3);
      }
    }
  }
  else {
    puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
    FUN_00805040(param_3);
  }
  *in_FS_OFFSET = uStack_28;
  puStack_20 = &LAB_00815b9f;
  puStack_24 = (undefined1 *)0x815b97;
  FUN_00804934((int *)&local_14);
  return;
}

