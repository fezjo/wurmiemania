// 0088c5b4 FUN_0088c5b4 size=168

int * FUN_0088c5b4(int *param_1,char param_2,int param_3,undefined4 param_4,int param_5)

{
  int extraout_ECX;
  char extraout_DL;
  char cVar1;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffd4;
  undefined4 in_stack_ffffffd8;
  
  cVar1 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffd4,in_stack_ffffffd8);
    param_3 = extraout_ECX;
    cVar1 = extraout_DL;
  }
  param_1[1] = param_3;
  param_1[2] = param_5;
  glMatrixMode();
  glPushMatrix();
  glLoadIdentity();
  gluOrtho2D();
  glMatrixMode();
  glPushMatrix();
  glLoadMatrixf();
  FUN_0088c6ec((int)param_1);
  param_1[9] = 0x7fffffff;
  if (cVar1 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = param_4;
  }
  return param_1;
}

