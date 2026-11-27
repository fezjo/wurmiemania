// 00844a68 FUN_00844a68 size=133

void FUN_00844a68(int *param_1,int param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 extraout_ECX;
  int *piVar3;
  undefined4 extraout_EDX;
  int local_14 [2];
  undefined4 local_c;
  int *local_8;
  
  piVar3 = local_14 + 4;
  local_8 = param_1;
  iVar1 = FUN_00842e1c((int)param_1,param_2,param_3);
  if (iVar1 == 0) {
    if ((char)param_3 != '\0') {
      FUN_00817c4c(*(undefined4 *)(param_2 + 0x40),*(undefined4 *)(param_2 + 0x44),local_14);
      iVar1 = FUN_00843610((int)local_8,local_14,&local_c);
      if (iVar1 == 0) {
        iVar1 = 0;
      }
      else {
        iVar1 = *(int *)(iVar1 + 4);
      }
      uVar2 = FUN_00844834(param_2,iVar1);
      (**(code **)(*local_8 + 8))(local_8,param_2,uVar2,iVar1);
    }
  }
  else {
    if ((char)param_3 == '\0') {
      FUN_008448b0(iVar1,extraout_EDX,extraout_ECX,(int)(local_14 + 4));
    }
    else {
      piVar3 = local_14 + 4;
      FUN_00844930(iVar1,extraout_EDX,extraout_ECX,(int)(local_14 + 4));
    }
    iVar1 = *(int *)local_8[5];
    (**(code **)(iVar1 + 0x7c))((int *)local_8[5],iVar1,piVar3);
  }
  return;
}

