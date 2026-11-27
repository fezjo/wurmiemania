// 00805d04 FUN_00805d04 size=40

void FUN_00805d04(int param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_008c203c;
  while( true ) {
    if (puVar1 == (undefined4 *)0x0) {
      return;
    }
    if (((param_1 == puVar1[1]) || (param_1 == puVar1[2])) || (param_1 == puVar1[3])) break;
    puVar1 = (undefined4 *)*puVar1;
  }
  FUN_00805cbc((int)puVar1);
  return;
}

