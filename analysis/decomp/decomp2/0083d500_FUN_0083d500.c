// 0083d500 FUN_0083d500 size=123

void FUN_0083d500(int *param_1,int *param_2)

{
  bool bVar1;
  undefined4 uVar2;
  
  FUN_0083b254((int)param_1,0xb036,param_2,0);
  uVar2 = FUN_00803d10(param_2,(int)PTR_LAB_008364a4);
  if ((char)uVar2 == '\0') {
    bVar1 = FUN_00840b60((int)param_1);
    if (bVar1) {
      FUN_0083a4f4((int)param_2,*(char *)((int)param_2 + 0x57),'\0');
    }
  }
  else {
    FUN_0083d378(param_2,'\x01');
    FUN_0083dde0(param_2);
  }
  FUN_0083d3e4((int)param_1,param_2);
  FUN_0083b254((int)param_1,0xb02c,param_2,0);
  FUN_0083d148(param_1);
  return;
}

