// 0080f7dc FUN_0080f7dc size=51

void FUN_0080f7dc(DWORD param_1,uint param_2,uint param_3)

{
  if (param_1 != 0) {
    if (param_1 == 0x80020005) {
      FUN_0080f348(param_2,param_3);
    }
    else if (param_1 == 0x8002000a) {
      FUN_0080f48c(param_2,param_3);
    }
    else {
      FUN_0080f57c(param_1);
    }
  }
  return;
}

