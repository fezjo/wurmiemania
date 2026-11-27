// 00854754 FUN_00854754 size=34

void FUN_00854754(int *param_1,int *param_2,undefined4 param_3)

{
  char cVar1;
  
  cVar1 = *(char *)((int)param_1 + 0x22e);
  FUN_00854654(param_1,param_2,param_3);
  if (cVar1 == '\0') {
    (**(code **)(*param_1 + 0xc4))();
  }
  return;
}

