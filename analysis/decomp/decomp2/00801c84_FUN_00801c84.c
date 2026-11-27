// 00801c84 FUN_00801c84 size=47

undefined4 * FUN_00801c84(uint param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_008c5624;
  while( true ) {
    if ((undefined4 **)puVar1 == &DAT_008c5624) {
      DAT_008c55c4 = 3;
      return (undefined4 *)0x0;
    }
    if (((uint)puVar1[2] <= param_1) && (param_1 < (uint)(puVar1[2] + puVar1[3]))) break;
    puVar1 = (undefined4 *)*puVar1;
  }
  return puVar1;
}

