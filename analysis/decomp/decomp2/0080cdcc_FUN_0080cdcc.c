// 0080cdcc FUN_0080cdcc size=88

int FUN_0080cdcc(undefined *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  if (0 < param_2) {
    iVar1 = FUN_00804bf4((int)param_1);
    if ((param_2 <= iVar1) && (iVar2 = param_2, DAT_008c574c != '\0')) {
      iVar1 = 1;
      iVar2 = 0;
      if (0 < param_2) {
        do {
          if ((*(byte *)((int)&DAT_008c213c + ((int)(uint)(byte)param_1[iVar1 + -1] >> 3)) >>
               ((byte)param_1[iVar1 + -1] & 7) & 1) == 0) {
            iVar1 = iVar1 + 1;
          }
          else {
            iVar1 = FUN_0080cfdc(param_1,iVar1);
          }
          iVar2 = iVar2 + 1;
        } while (iVar1 <= param_2);
      }
    }
  }
  return iVar2;
}

