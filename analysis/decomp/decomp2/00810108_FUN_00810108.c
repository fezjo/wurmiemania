// 00810108 FUN_00810108 size=107

void FUN_00810108(undefined4 param_1,VARIANTARG *param_2,int *param_3)

{
  VARTYPE VVar1;
  int iVar2;
  undefined4 unaff_EBP;
  int *local_14;
  
  VVar1 = (param_2->n1).n2.vt;
  local_14 = param_3;
  if (VVar1 == 0x101) {
    FUN_0080feec(param_1,param_2,(short)param_3);
  }
  else {
    iVar2 = FUN_00815094(CONCAT22((short)((uint)unaff_EBP >> 0x10),VVar1),&local_14);
    if ((char)iVar2 == '\0') {
      iVar2 = FUN_00815094((uint)param_3,&local_14);
      if ((char)iVar2 == '\0') {
        FUN_00810088(param_1,(ushort *)param_2,(uint)param_3);
      }
      else {
        (**(code **)(*local_14 + 0x18))(local_14,param_1,param_2);
      }
    }
    else {
      (**(code **)(*local_14 + 0x1c))(local_14,param_1,param_2,param_3);
    }
  }
  return;
}

