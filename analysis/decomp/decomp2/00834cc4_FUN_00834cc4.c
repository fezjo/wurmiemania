// 00834cc4 FUN_00834cc4 size=26

byte FUN_00834cc4(undefined4 param_1,int param_2)

{
  byte local_b;
  
  local_b = (byte)((uint)*(undefined4 *)(param_2 + 0xc) >> 8);
  return local_b ^ 1;
}

