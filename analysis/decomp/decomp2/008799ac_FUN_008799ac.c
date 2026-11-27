// 008799ac FUN_008799ac size=88

undefined4 * FUN_008799ac(int param_1,uint *param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  int *piVar2;
  
  puVar1 = (undefined4 *)FUN_00878b4c(*(int **)(param_1 + 0x34),param_2,param_3);
  FUN_008787b4(puVar1,param_2);
  piVar2 = (int *)FUN_008777a4(puVar1[6]);
  FUN_00875fa4(piVar2,'\x05');
  FUN_00875f94(piVar2,'\x01');
  FUN_00875fb4(piVar2,'\x01');
  FUN_00875fc4(piVar2,'\0');
  (**(code **)(*(int *)piVar2[9] + 8))((int *)piVar2[9],param_3);
  return puVar1;
}

