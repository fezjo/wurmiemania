// 0080b45c FUN_0080b45c size=69

int FUN_0080b45c(undefined *param_1,int *param_2)

{
  int iVar1;
  
  while( true ) {
    iVar1 = FUN_00804bf4((int)param_1);
    if ((iVar1 < *param_2) ||
       (iVar1 = CONCAT31((int3)((uint)*param_2 >> 8),param_1[*param_2 + -1] + -0x3a),
       (byte)(param_1[*param_2 + -1] - 0x30) < 10)) break;
    if ((*(byte *)((int)&DAT_008c213c + ((int)(uint)(byte)param_1[*param_2 + -1] >> 3)) >>
         ((byte)param_1[*param_2 + -1] & 7) & 1) == 0) {
      *param_2 = *param_2 + 1;
    }
    else {
      iVar1 = FUN_0080cfdc(param_1,*param_2);
      *param_2 = iVar1;
    }
  }
  return iVar1;
}

