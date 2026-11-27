// 0083fc04 FUN_0083fc04 size=53

void FUN_0083fc04(int *param_1,int param_2)

{
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 uVar1;
  
  FUN_0083bd28(param_1,param_2);
  uVar1 = extraout_var;
  if ((PTR_DAT_008c4104[0xd] != '\0') && (*(int *)(param_2 + 4) == 0)) {
    FUN_0083de28((int)param_1);
    uVar1 = extraout_var_00;
  }
  FUN_0083d618((int)param_1,CONCAT22(uVar1,0xb03d));
  return;
}

