// 0085aae8 FUN_0085aae8 size=38

uint FUN_0085aae8(int param_1,undefined4 param_2,uint param_3)

{
  uint local_8;
  
  local_8 = param_3 & 0xffffff00;
  if (*(short *)(param_1 + 0xca) != 0) {
    param_1 = (**(code **)(param_1 + 200))(*(undefined4 *)(param_1 + 0xcc),param_2,&local_8);
  }
  return CONCAT31((int3)((uint)param_1 >> 8),(undefined1)local_8);
}

