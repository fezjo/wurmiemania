// 00808f40 FUN_00808f40 size=75

void FUN_00808f40(byte param_1,char param_2,int *param_3)

{
  if (param_2 == '\0') {
    FUN_00804988(param_3,(undefined4 *)(&PTR_DAT_008c2168)[param_1]);
  }
  else {
    FUN_00808dd8();
    if (param_1 == 0) {
      FUN_00804988(param_3,(undefined4 *)*DAT_008c578c);
      return;
    }
    FUN_00804988(param_3,(undefined4 *)*DAT_008c5788);
  }
  return;
}

