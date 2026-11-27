// 00821ad8 FUN_00821ad8 size=120

void FUN_00821ad8(int *param_1,char param_2)

{
  undefined4 *puVar1;
  int *piVar2;
  int *piVar3;
  byte extraout_DL;
  
  piVar2 = FUN_00803f50(param_1,param_2);
  FUN_00821d2c((int)piVar2);
  if (piVar2[5] != 0) {
    while ((puVar1 = (undefined4 *)piVar2[5], puVar1 != (undefined4 *)0x0 && (0 < (int)puVar1[2])))
    {
      piVar3 = (int *)FUN_00819334(puVar1,puVar1[2] + -1);
      (**(code **)(*piVar3 + 0x10))(piVar3,piVar2,1);
    }
    FUN_0080de98(piVar2 + 5);
  }
  FUN_00821cd4(piVar2);
  if ((int *)piVar2[1] != (int *)0x0) {
    FUN_00821c9c((int *)piVar2[1],(int)piVar2);
  }
  FUN_00819930(piVar2,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00803f38(piVar2);
  }
  return;
}

