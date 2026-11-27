// 00813c64 FUN_00813c64 size=154

void FUN_00813c64(int *param_1,short *param_2,int *param_3)

{
  short sVar1;
  undefined2 uVar4;
  int iVar2;
  int *piVar3;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  int *local_c;
  
  sVar1 = *param_2;
  uVar4 = (undefined2)((uint)param_1 >> 0x10);
  local_c = param_3;
  if (sVar1 == 0) {
    FUN_008062d4(param_1);
  }
  else if (sVar1 == 1) {
    if (DAT_008c2350 != '\0') {
      FUN_0080f348(CONCAT22(uVar4,1),CONCAT22((short)((uint)param_2 >> 0x10),9));
    }
    FUN_008062d4(param_1);
  }
  else if (sVar1 == 9) {
    FUN_008062ec(param_1,*(int **)(param_2 + 4));
  }
  else if (sVar1 == 0x4009) {
    FUN_008062ec(param_1,(int *)**(undefined4 **)(param_2 + 4));
  }
  else {
    iVar2 = FUN_00815094(CONCAT22(uVar4,*param_2),&local_c);
    uVar4 = extraout_var;
    if ((char)iVar2 != '\0') {
      piVar3 = FUN_008062d4(param_1);
      iVar2 = FUN_00803c38(local_c,(int *)&DAT_00813d00,piVar3);
      uVar4 = extraout_var_00;
      if ((char)iVar2 != '\0') {
        return;
      }
    }
    FUN_0080f348(CONCAT22((short)((uint)iVar2 >> 0x10),*param_2),CONCAT22(uVar4,9));
  }
  return;
}

