// 00808dd8 FUN_00808dd8 size=111

void FUN_00808dd8(void)

{
  int iVar1;
  
  iVar1 = FUN_00805a60((int)DAT_008c5788);
  if (iVar1 == 0) {
    FUN_00805c1c((int *)&DAT_008c5788,(int)PTR_DAT_00808638,1,1);
    FUN_00804988(DAT_008c5788,(undefined4 *)&DAT_00808e50);
  }
  iVar1 = FUN_00805a60((int)DAT_008c578c);
  if (iVar1 == 0) {
    FUN_00805c1c((int *)&DAT_008c578c,(int)PTR_DAT_0080865c,1,1);
    FUN_00804988(DAT_008c578c,(undefined4 *)"False");
  }
  return;
}

