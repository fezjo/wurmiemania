// 00841a08 FUN_00841a08 size=63

void FUN_00841a08(int *param_1,char param_2)

{
  int *piVar1;
  byte extraout_DL;
  
  piVar1 = FUN_00803f50(param_1,param_2);
  if (piVar1 == DAT_008c2bcc) {
    FUN_0083728c((int *)0x0);
  }
  FUN_00803b84((int *)piVar1[0x58]);
  FUN_00839294(piVar1,extraout_DL & 0xfc);
  if ('\0' < (char)extraout_DL) {
    FUN_00803f38(piVar1);
  }
  return;
}

