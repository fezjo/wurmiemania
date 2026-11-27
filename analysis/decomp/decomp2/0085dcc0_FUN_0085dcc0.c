// 0085dcc0 FUN_0085dcc0 size=99

int * FUN_0085dcc0(int *param_1,char param_2,int param_3)

{
  int extraout_ECX;
  int iVar1;
  char extraout_DL;
  char cVar2;
  int *piVar3;
  int *piVar4;
  undefined4 *in_FS_OFFSET;
  byte bVar5;
  undefined4 in_stack_fffffe30;
  undefined4 in_stack_fffffe34;
  int local_1b4 [108];
  
  bVar5 = 0;
  cVar2 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_fffffe30,in_stack_fffffe34);
    param_3 = extraout_ECX;
    cVar2 = extraout_DL;
  }
  FUN_0085d908(param_1,'\0',param_3);
  FUN_0085c2b8(local_1b4);
  piVar3 = local_1b4;
  piVar4 = param_1 + 0x850;
  for (iVar1 = 0x6c; iVar1 != 0; iVar1 = iVar1 + -1) {
    *piVar4 = *piVar3;
    piVar3 = piVar3 + (uint)bVar5 * -2 + 1;
    piVar4 = piVar4 + (uint)bVar5 * -2 + 1;
  }
  if (cVar2 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_fffffe30;
  }
  return param_1;
}

