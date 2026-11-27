// 0083b120 FUN_0083b120 size=43

void FUN_0083b120(int *param_1,LPPOINT param_2)

{
  LONG local_10;
  LONG local_c;
  
  GetCursorPos(param_2);
  FUN_00839c00(param_1,&param_2->x,&local_10);
  param_2->x = local_10;
  param_2->y = local_c;
  return;
}

