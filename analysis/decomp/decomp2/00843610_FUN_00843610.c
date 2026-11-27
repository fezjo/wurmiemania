// 00843610 FUN_00843610 size=133

int FUN_00843610(int param_1,int *param_2,undefined4 *param_3)

{
  int *piVar1;
  int iVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined1 *puVar3;
  undefined1 *puVar4;
  int local_14;
  undefined1 local_10 [12];
  
  puVar3 = local_10 + 0xc;
  puVar4 = local_10 + 0xc;
  local_14 = 0;
  *param_3 = 0;
  piVar1 = FUN_0084357c(param_2,0,param_3,(int)(local_10 + 0xc));
  if ((piVar1 == (int *)0x0) || (*(int *)(param_1 + 0x14) != piVar1[0x28])) {
    iVar2 = FUN_00842bd0(*(int *)(param_1 + 100));
    if ((iVar2 != 0) && (piVar1 == (int *)0x0)) {
      iVar2 = FUN_00842bd0(*(int *)(param_1 + 100));
      FUN_00843350(iVar2,extraout_EDX,extraout_ECX,(int)puVar4);
    }
  }
  else {
    local_14 = FUN_00842e1c(param_1,(int)piVar1,(int)puVar3);
    if (local_14 != 0) {
      *param_3 = 1;
    }
  }
  return local_14;
}

