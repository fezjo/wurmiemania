// 00803c08 FUN_00803c08 size=44

void FUN_00803c08(int *param_1,undefined *UNRECOVERED_JUMPTABLE,int *param_3)

{
  if ((undefined *)0xfeffffff < UNRECOVERED_JUMPTABLE) {
    FUN_008062ec(param_3,*(int **)(((uint)UNRECOVERED_JUMPTABLE & 0xffffff) + (int)param_1));
    return;
  }
  if (UNRECOVERED_JUMPTABLE < (undefined *)0xfe000000) {
                    /* WARNING: Could not recover jumptable at 0x00803c21. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)UNRECOVERED_JUMPTABLE)();
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00803c1f. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)((int)(short)UNRECOVERED_JUMPTABLE + *param_1))();
  return;
}

