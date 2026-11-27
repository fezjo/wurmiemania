// 0083dc24 FUN_0083dc24 size=84

void FUN_0083dc24(int *param_1)

{
  int iVar1;
  undefined4 *puVar2;
  int *piVar3;
  
  iVar1 = FUN_0083a020((int)param_1);
  if (iVar1 < 1) {
    puVar2 = FUN_00809524("");
    param_1[0x19] = (int)puVar2;
  }
  else {
    piVar3 = FUN_00809504(iVar1 + 1);
    param_1[0x19] = (int)piVar3;
    iVar1 = FUN_00809518((int)piVar3);
    FUN_0083a030((int)param_1,piVar3,iVar1);
  }
  FUN_00838ae4();
  (**(code **)(*param_1 + 0xac))();
  return;
}

