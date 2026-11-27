// 0081a364 FUN_0081a364 size=47

void FUN_0081a364(int *param_1,int param_2)

{
  undefined4 uVar1;
  int *piVar2;
  
  uVar1 = FUN_00819334((undefined4 *)param_1[2],param_2);
  (**(code **)(*param_1 + 0x14))(param_1,uVar1,2);
  piVar2 = (int *)FUN_00819334((undefined4 *)param_1[2],param_2);
  FUN_00803b84(piVar2);
  return;
}

