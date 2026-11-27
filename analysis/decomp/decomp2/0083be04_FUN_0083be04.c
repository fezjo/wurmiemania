// 0083be04 FUN_0083be04 size=131

int * FUN_0083be04(int *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  
  iVar1 = *param_2;
  iVar2 = param_2[1];
  iVar3 = param_2[2];
  iVar4 = param_2[3];
  piVar7 = (int *)0x0;
  iVar5 = (**(code **)(*param_1 + 0x58))();
  if (iVar5 != 0) {
    iVar5 = (**(code **)(*param_1 + 0x58))();
    iVar6 = FUN_00803acc(param_1);
    if (iVar5 != iVar6) {
      iVar5 = (**(code **)(*param_1 + 0x58))();
      piVar7 = (int *)(**(code **)(iVar5 + 0x2c))(iVar5,1,*(undefined4 *)PTR_DAT_008c3eb8);
      FUN_00839850(piVar7,iVar2);
      FUN_0083982c(piVar7,iVar1);
      FUN_00839ad8(piVar7,iVar3 - iVar1);
      FUN_00839b1c(piVar7,iVar4 - iVar2);
    }
  }
  return piVar7;
}

