// 00831b3c FUN_00831b3c size=75

int * FUN_00831b3c(int *param_1,char param_2,undefined4 param_3)

{
  undefined1 uVar1;
  int iVar2;
  char extraout_DL;
  char cVar3;
  undefined4 *in_FS_OFFSET;
  undefined4 in_stack_ffffffe8;
  undefined4 in_stack_ffffffec;
  
  cVar3 = '\0';
  if (param_2 != '\0') {
    param_1 = (int *)FUN_00803ee8((int)param_1,param_2,param_3,in_stack_ffffffe8,in_stack_ffffffec);
    cVar3 = extraout_DL;
  }
  uVar1 = FUN_0082e4c4();
  *(undefined1 *)((int)param_1 + 5) = uVar1;
  iVar2 = FUN_00831814();
  *(bool *)(param_1 + 1) = 0x5ffff < iVar2;
  FUN_00832298((int)param_1);
  if (cVar3 != '\0') {
    FUN_00803f40(param_1);
    *in_FS_OFFSET = in_stack_ffffffe8;
  }
  return param_1;
}

