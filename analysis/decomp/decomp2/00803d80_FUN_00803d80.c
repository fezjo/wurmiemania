// 00803d80 FUN_00803d80 size=21

void FUN_00803d80(int *param_1,undefined4 param_2,undefined4 param_3)

{
  code *UNRECOVERED_JUMPTABLE;
  undefined1 in_ZF;
  
  FUN_00803d50(*param_1);
  if ((bool)in_ZF) {
    FUN_00802b84();
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00803d8d. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(param_1);
  return;
}

