// 0080cfa0 FUN_0080cfa0 size=57

int FUN_0080cfa0(undefined *param_1,int param_2)

{
  int iVar1;
  undefined *puVar2;
  
  iVar1 = 1;
  if ((DAT_008c574c != '\0') &&
     ((*(byte *)((int)&DAT_008c213c + ((int)(uint)(byte)param_1[param_2 + -1] >> 3)) >>
       ((byte)param_1[param_2 + -1] & 7) & 1) != 0)) {
    puVar2 = FUN_00804df4(param_1);
    iVar1 = FUN_0080cf78(puVar2 + param_2 + -1);
  }
  return iVar1;
}

