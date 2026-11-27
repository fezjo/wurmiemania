// 0081dbe0 FUN_0081dbe0 size=155

void FUN_0081dbe0(int param_1,int *param_2,uint param_3)

{
  uint uVar1;
  undefined4 *puVar2;
  uint local_c;
  
  local_c = param_3;
  uVar1 = FUN_0081ebd0(param_1,param_2,param_3);
  switch(uVar1 & 0x7f) {
  case 0:
    FUN_00804988(param_2,(undefined4 *)&DAT_0081dcd8);
    break;
  default:
    FUN_0081cc6c();
    break;
  case 7:
    FUN_0081d194(param_1,&local_c,1);
    FUN_00804a24(param_2,(undefined4 *)0x0,local_c & 0xff);
    puVar2 = (undefined4 *)thunk_FUN_00804e00(param_2);
    FUN_0081d194(param_1,puVar2,local_c & 0xff);
    break;
  case 8:
    FUN_00804988(param_2,(undefined4 *)"False");
    break;
  case 9:
    FUN_00804988(param_2,(undefined4 *)&DAT_0081dcbc);
    break;
  case 0xd:
    FUN_00804988(param_2,(undefined4 *)&DAT_0081dccc);
  }
  return;
}

