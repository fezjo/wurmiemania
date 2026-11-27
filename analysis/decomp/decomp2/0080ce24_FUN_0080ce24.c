// 0080ce24 FUN_0080ce24 size=141

void FUN_0080ce24(undefined *param_1,int param_2,int *param_3,int *param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = FUN_00804bf4((int)param_1);
  iVar3 = 1;
  iVar2 = 1;
  while ((iVar2 < iVar1 && (iVar3 < param_2))) {
    iVar3 = iVar3 + 1;
    if ((*(byte *)((int)&DAT_008c213c + ((int)(uint)(byte)param_1[iVar2 + -1] >> 3)) >>
         ((byte)param_1[iVar2 + -1] & 7) & 1) == 0) {
      iVar2 = iVar2 + 1;
    }
    else {
      iVar2 = FUN_0080cfdc(param_1,iVar2);
    }
  }
  if (((iVar3 == param_2) && (iVar2 < iVar1)) &&
     ((*(byte *)((int)&DAT_008c213c + ((int)(uint)(byte)param_1[iVar2 + -1] >> 3)) >>
       ((byte)param_1[iVar2 + -1] & 7) & 1) != 0)) {
    iVar2 = FUN_0080cfdc(param_1,iVar2);
    iVar2 = iVar2 + -1;
  }
  *param_3 = iVar3;
  *param_4 = iVar2;
  return;
}

