// 0081e9f4 FUN_0081e9f4 size=60

void FUN_0081e9f4(int param_1,int *param_2,uint param_3)

{
  undefined4 *puVar1;
  uint local_c;
  
  local_c = param_3;
  FUN_0081d194(param_1,&local_c,1);
  FUN_00804a24(param_2,(undefined4 *)0x0,local_c & 0xff);
  puVar1 = (undefined4 *)thunk_FUN_00804e00(param_2);
  FUN_0081d194(param_1,puVar1,local_c & 0xff);
  return;
}

