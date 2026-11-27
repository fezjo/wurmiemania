// 0081e0dc FUN_0081e0dc size=69

void FUN_0081e0dc(int *param_1,undefined4 *param_2,undefined4 param_3)

{
  char cVar1;
  code *pcVar2;
  int local_c;
  int *local_8;
  
  local_8 = param_1;
  pcVar2 = (code *)FUN_00818b4c(*(int *)*param_2);
  if ((pcVar2 == (code *)0x0) || (cVar1 = (*pcVar2)(param_3,&local_c), cVar1 == '\0')) {
    FUN_0081cc6c();
    return;
  }
  FUN_008157c0(local_8,param_2,local_c);
  return;
}

