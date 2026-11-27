// 00833438 FUN_00833438 size=144

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int * FUN_00833438(int *param_1,char param_2,int *param_3)

{
  int iVar1;
  undefined4 uVar2;
  int *extraout_ECX;
  char extraout_DL;
  char cVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe8;
  undefined4 in_stack_ffffffec;
  
  cVar3 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffe8,in_stack_ffffffec);
    param_3 = extraout_ECX;
    cVar3 = extraout_DL;
  }
  FUN_008419ac(param_1,'\0',param_3);
  param_1[0x14] = param_1[0x14] | _DAT_008334c8;
  FUN_00839878(param_1,0x41);
  FUN_0083989c(param_1,0x11);
  *(undefined1 *)((int)param_1 + 0x16d) = 1;
  *(undefined1 *)(param_1 + 0x5c) = 1;
  iVar1 = FUN_00831b1c();
  uVar2 = FUN_00831bfc(iVar1);
  if ((char)uVar2 == '\0') {
    param_1[0x14] = param_1[0x14] | DAT_008334cc;
  }
  else {
    param_1[0x14] = ~DAT_008334cc & param_1[0x14];
  }
  if (cVar3 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe8;
  }
  return param_1;
}

