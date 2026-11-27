// 00828a80 FUN_00828a80 size=94

undefined4 FUN_00828a80(undefined4 param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined2 extraout_var;
  int aiStack_70 [10];
  int iStack_48;
  
  iVar1 = (**(code **)*param_2)();
  iVar2 = FUN_0081b84c(param_2);
  if (100 < iVar1 - iVar2) {
    (**(code **)(*param_2 + 0xc))(param_2,aiStack_70,100);
    uVar3 = (**(code **)(*param_2 + 0x14))(param_2,0xffffff9c,CONCAT22(extraout_var,1));
    if ((aiStack_70[0] == 1) && (iStack_48 == 0x464d4520)) {
      return CONCAT31((int3)((uint)uVar3 >> 8),1);
    }
  }
  return 0;
}

