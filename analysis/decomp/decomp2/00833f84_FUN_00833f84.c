// 00833f84 FUN_00833f84 size=81

void FUN_00833f84(int *param_1,int param_2)

{
  int *piVar1;
  undefined4 uVar2;
  
  piVar1 = *(int **)(param_2 + 8);
  uVar2 = FUN_00803d10(piVar1,(int)PTR_PTR_00832d68);
  if ((char)uVar2 == '\0') {
    *(char *)((int)param_1 + 0x212) = (char)param_1[0x84];
  }
  else {
    *(bool *)((int)param_1 + 0x212) = param_1 == piVar1;
  }
  (**(code **)(*param_1 + 0xd0))(param_1,*(undefined1 *)((int)param_1 + 0x212));
  FUN_0083fd14((int)param_1,param_2);
  return;
}

