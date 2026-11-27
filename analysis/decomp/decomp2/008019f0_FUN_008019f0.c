// 008019f0 FUN_008019f0 size=140

void FUN_008019f0(int param_1,int param_2,int *param_3)

{
  uint uVar1;
  uint uVar2;
  LPVOID local_1c;
  int local_18;
  LPVOID local_14;
  int local_10;
  
  uVar1 = param_1 + 0x3fffU & 0xffffc000;
  uVar2 = param_2 + param_1 & 0xffffc000;
  if (uVar1 < uVar2) {
    FUN_008017bc(uVar1,uVar2 - uVar1,param_3);
    FUN_00801490(&DAT_008c55f8,param_3,(int *)&local_1c);
    if (local_1c != (LPVOID)0x0) {
      FUN_00801670(local_1c,local_18,&local_14);
      local_1c = local_14;
      local_18 = local_10;
    }
    if (local_1c != (LPVOID)0x0) {
      FUN_00801500(&DAT_008c55f8,(uint *)&local_1c);
    }
  }
  else {
    *param_3 = 0;
  }
  return;
}

