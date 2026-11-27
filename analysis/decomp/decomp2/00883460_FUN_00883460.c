// 00883460 FUN_00883460 size=87

int * FUN_00883460(int *param_1,char param_2,undefined4 param_3)

{
  HWND hWnd;
  undefined4 extraout_ECX;
  char extraout_DL;
  char cVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe4;
  undefined4 in_stack_ffffffe8;
  
  cVar1 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffe4,in_stack_ffffffe8);
    param_3 = extraout_ECX;
    cVar1 = extraout_DL;
  }
  FUN_00803b54(param_1,'\0',param_3);
  hWnd = FUN_00822bd8();
  param_1[1] = (int)hWnd;
  PostMessageA(hWnd,DAT_008c873c,0,0);
  if (cVar1 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe4;
  }
  return param_1;
}

