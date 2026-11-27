// 0082aea4 FUN_0082aea4 size=171

void FUN_0082aea4(int *param_1,HANDLE param_2)

{
  int iVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 uVar2;
  undefined1 auStack_7b [3];
  undefined4 local_5c [21];
  HPALETTE local_8;
  
  iVar1 = param_1[10];
  if (param_2 != *(HANDLE *)(iVar1 + 8)) {
    FUN_0082a534((int)param_1);
    FUN_0080315c(local_5c,0x54,0);
    if (param_2 != (HANDLE)0x0) {
      GetObjectA(param_2,0x54,local_5c);
    }
    if (*(int *)(iVar1 + 4) == 1) {
      local_8 = *(HPALETTE *)(iVar1 + 0x10);
      *(undefined4 *)(iVar1 + 0x10) = 0;
    }
    else if (*(HPALETTE *)(iVar1 + 0x10) == DAT_008c588c) {
      local_8 = DAT_008c588c;
    }
    else {
      local_8 = FUN_00829a60(*(HPALETTE *)(iVar1 + 0x10));
    }
    *in_FS_OFFSET = auStack_7b + 7;
    uVar2 = 0;
    FUN_0082a7a4((int)param_1,param_2,local_8,(int *)0x0,0,local_5c);
    *in_FS_OFFSET = uVar2;
    (**(code **)(*param_1 + 0x10))(param_1,param_1);
  }
  return;
}

