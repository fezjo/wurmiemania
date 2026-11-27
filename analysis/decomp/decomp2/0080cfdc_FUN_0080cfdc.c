// 0080cfdc FUN_0080cfdc size=57

int FUN_0080cfdc(undefined *param_1,int param_2)

{
  undefined *puVar1;
  int iVar2;
  
  iVar2 = param_2 + 1;
  if ((DAT_008c574c != '\0') &&
     ((*(byte *)((int)&DAT_008c213c + ((int)(uint)(byte)param_1[param_2 + -1] >> 3)) >>
       ((byte)param_1[param_2 + -1] & 7) & 1) != 0)) {
    puVar1 = FUN_00804df4(param_1);
    iVar2 = FUN_0080cf78(puVar1 + param_2 + -1);
    iVar2 = iVar2 + param_2;
  }
  return iVar2;
}

