// 00813b98 FUN_00813b98 size=185

void FUN_00813b98(int *param_1,VARIANTARG *param_2,int *param_3)

{
  uint uVar1;
  int iVar2;
  int *piVar3;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 uVar4;
  int *local_c;
  
  uVar1 = (uint)(param_2->n1).n2.vt;
  local_c = param_3;
  if (uVar1 < 0xe) {
    if (uVar1 != 0xd) {
      if (uVar1 == 0) {
        FUN_008062d4(param_1);
        return;
      }
      if (uVar1 == 1) {
        if (DAT_008c2350 != '\0') {
          FUN_0080f348(1,CONCAT22((short)((uint)param_2 >> 0x10),0xd));
        }
        FUN_008062d4(param_1);
        return;
      }
      iVar2 = uVar1 - 9;
      if (iVar2 != 0) goto LAB_00813c19;
    }
    FUN_008062ec(param_1,(int *)(param_2->n1).n2.n3.bstrVal);
  }
  else {
    if (uVar1 == 0x101) {
      FUN_00813b20(param_1,param_2);
      return;
    }
    if ((uVar1 == 0x4009) || (iVar2 = uVar1 - 0x400d, iVar2 == 0)) {
      FUN_008062ec(param_1,(int *)*(param_2->n1).n2.n3.pbstrVal);
      return;
    }
LAB_00813c19:
    iVar2 = FUN_00815094(CONCAT22((short)((uint)iVar2 >> 0x10),(param_2->n1).n2.vt),&local_c);
    uVar4 = extraout_var;
    if ((char)iVar2 != '\0') {
      piVar3 = FUN_008062d4(param_1);
      iVar2 = FUN_00803c38(local_c,(int *)&DAT_00813c54,piVar3);
      uVar4 = extraout_var_00;
      if ((char)iVar2 != '\0') {
        return;
      }
    }
    FUN_0080f348(CONCAT22((short)((uint)iVar2 >> 0x10),(param_2->n1).n2.vt),CONCAT22(uVar4,0xd));
  }
  return;
}

