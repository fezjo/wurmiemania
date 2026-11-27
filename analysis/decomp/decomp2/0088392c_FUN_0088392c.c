// 0088392c FUN_0088392c size=62

void FUN_0088392c(int param_1,char param_2)

{
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar1;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 uVar2;
  float10 in_ST0;
  
  if ((param_2 != *(char *)(param_1 + 0x58)) &&
     (*(char *)(param_1 + 0x58) = param_2, (*(byte *)(param_1 + 0x1c) & 0x10) == 0)) {
    if (param_2 == '\0') {
      FUN_00883d34(param_1);
      *(double *)(param_1 + 0x48) = (double)in_ST0;
      uVar1 = extraout_ECX_00;
      uVar2 = extraout_EDX_00;
    }
    else {
      FUN_00883d34(param_1);
      *(double *)(param_1 + 0x70) =
           (double)((in_ST0 + (float10)*(double *)(param_1 + 0x70)) -
                   (float10)*(double *)(param_1 + 0x48));
      uVar1 = extraout_ECX;
      uVar2 = extraout_EDX;
    }
    FUN_008838fc(param_1,uVar2,uVar1);
  }
  return;
}

