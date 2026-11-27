// 0081f064 FUN_0081f064 size=113

int FUN_0081f064(int param_1,int param_2,int param_3)

{
  undefined4 uVar1;
  int local_c;
  
  local_c = param_3;
  local_c = FUN_0081d0c4(param_1,*(undefined4 **)(param_1 + 0x18),param_2);
  if (((local_c == 0) && (*(int *)(param_1 + 0x1c) != 0)) &&
     (*(int *)(param_1 + 0x1c) != *(int *)(param_1 + 0x18))) {
    local_c = FUN_0081d0c4(param_1,*(undefined4 **)(param_1 + 0x1c),param_2);
  }
  if (*(short *)(param_1 + 0x62) != 0) {
    (**(code **)(param_1 + 0x60))(*(undefined4 *)(param_1 + 100),param_1,param_2,&local_c);
  }
  if ((local_c == 0) ||
     (uVar1 = thunk_FUN_00803db4(local_c,(int)PTR_PTR_00817974), (char)uVar1 == '\0')) {
    FUN_00818748(param_2);
    return local_c;
  }
  return local_c;
}

