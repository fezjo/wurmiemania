// 0080baf4 FUN_0080baf4 size=136

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0080baf4(undefined *param_1,double *param_2)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 unaff_EBX;
  int local_24 [2];
  double local_1c;
  undefined4 local_14;
  undefined4 uStack_10;
  
  uVar3 = CONCAT31((int3)((uint)unaff_EBX >> 8),1);
  local_24[0] = 1;
  local_14 = 0;
  uStack_10 = 0;
  cVar1 = FUN_0080b554(param_1,local_24,&local_1c);
  if (cVar1 == '\0') {
LAB_0080bb3f:
    uVar3 = FUN_0080bac0((int)param_1,param_2);
  }
  else {
    iVar2 = FUN_00804bf4((int)param_1);
    if (local_24[0] <= iVar2) {
      cVar1 = FUN_0080b898((int)param_1,local_24,(double *)&local_14);
      if (cVar1 == '\0') goto LAB_0080bb3f;
    }
    if (local_1c < (double)_DAT_0080bb7c) {
      *param_2 = local_1c - (double)CONCAT44(uStack_10,local_14);
    }
    else {
      *param_2 = local_1c + (double)CONCAT44(uStack_10,local_14);
    }
  }
  return uVar3;
}

