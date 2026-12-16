/*
Copyright (C) 2017-2026 J. Williams

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

/* Functions used to process raw app data files */

#include "proc_data_parser.h"

//Maps asset names to their IDs using a predefined map.
//Used for example to identify parseed textures based on their filePath. 
static unsigned int nameToAssetID(const char *name, const asset_mapping *restrict map){
  unsigned int i;
  for(i=0;i<map->numAssets;i++){
    if(i<MAX_NUM_ASSETS){
			if(SDL_strcmp(name,map->assetID[i])==0){
				return i;
			}
		}else{
			SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"too many assets, could not find asset with name: %s\n",name);
  		exit(-1);
		}
  }
  SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not find asset with name: %s\n",name);
  exit(-1);
  return 0;
}

//parses app rules
static int parseAppRules(app_data *restrict dat, asset_mapping *restrict stringIDmap, const char *appBasePath){
  FILE *inp;
  char str[256], str2[256], filePath[528];
  char *tok;
	char *saveptr = NULL;
  SDL_snprintf(filePath,528,"%sdata/app_rules.txt",appBasePath);
  inp = fopen(filePath, "r");
  if(inp!=NULL){
    while(!(feof(inp))){ //go until the end of file is reached
      if(fgets(str,256,inp)!=NULL){
        str[strcspn(str,"\r\n")] = 0; //strips newline characters from the string read by fgets
        if(SDL_strcmp(str,"")!=0){
          tok = SDL_strtok_r(str," ",&saveptr);
          if(SDL_strcmp(tok,"app_name") == 0){
            tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string
            SDL_strlcpy(dat->rules.appName,tok,63);
          }else if(SDL_strcmp(tok,"bg_col") == 0){
            tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string
            SDL_strlcpy(str2,tok,255);
            tok = SDL_strtok_r(str2,",",&saveptr);
            if(tok!=NULL){
              dat->rules.themeRules.themeBgCol[UITHEME_LIGHT].r = (float)SDL_atof(tok);
              tok = SDL_strtok_r(NULL,",",&saveptr);
              if(tok!=NULL){
                dat->rules.themeRules.themeBgCol[UITHEME_LIGHT].g = (float)SDL_atof(tok);
                tok = SDL_strtok_r(NULL,",",&saveptr);
                if(tok!=NULL){
                  dat->rules.themeRules.themeBgCol[UITHEME_LIGHT].b = (float)SDL_atof(tok);
                  dat->rules.themeRules.themeBgCol[UITHEME_LIGHT].a = 1.0f;
                }else{
                  SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not bg_col color string in file: %s.\n",filePath);
                  return -1;
                }
              }else{
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not bg_col color string in file: %s.\n",filePath);
                return -1;
              }
            }else{
              SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not bg_col color string in file: %s.\n",filePath);
              return -1;
            }
          }else if(SDL_strcmp(tok,"bg_col_dark") == 0){
            tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string
            SDL_strlcpy(str2,tok,255);
            tok = SDL_strtok_r(str2,",",&saveptr);
            if(tok!=NULL){
              dat->rules.themeRules.themeBgCol[UITHEME_DARK].r = (float)SDL_atof(tok);
              tok = SDL_strtok_r(NULL,",",&saveptr);
              if(tok!=NULL){
                dat->rules.themeRules.themeBgCol[UITHEME_DARK].g = (float)SDL_atof(tok);
                tok = SDL_strtok_r(NULL,",",&saveptr);
                if(tok!=NULL){
                  dat->rules.themeRules.themeBgCol[UITHEME_DARK].b = (float)SDL_atof(tok);
                  dat->rules.themeRules.themeBgCol[UITHEME_DARK].a = 1.0f;
                }else{
                  SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not bg_col_dark color string in file: %s.\n",filePath);
                  return -1;
                }
              }else{
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not bg_col_dark color string in file: %s.\n",filePath);
                return -1;
              }
            }else{
              SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not bg_col_dark color string in file: %s.\n",filePath);
              return -1;
            }
          }else if(SDL_strcmp(tok,"text_col") == 0){
            tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string
            SDL_strlcpy(str2,tok,255);
            tok = SDL_strtok_r(str2,",",&saveptr);
            if(tok!=NULL){
              dat->rules.themeRules.textColNormal[UITHEME_LIGHT].r = (Uint8)floor(atof(tok)*255.0);
              tok = SDL_strtok_r(NULL,",",&saveptr);
              if(tok!=NULL){
                dat->rules.themeRules.textColNormal[UITHEME_LIGHT].g = (Uint8)floor(atof(tok)*255.0);
                tok = SDL_strtok_r(NULL,",",&saveptr);
                if(tok!=NULL){
                  dat->rules.themeRules.textColNormal[UITHEME_LIGHT].b = (Uint8)floor(atof(tok)*255.0);
                  dat->rules.themeRules.textColNormal[UITHEME_LIGHT].a = 255;
                }else{
                  SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse text_col color string in file: %s.\n",filePath);
                  return -1;
                }
              }else{
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse text_col color string in file: %s.\n",filePath);
                return -1;
              }
            }else{
              SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse text_col color string in file: %s.\n",filePath);
              return -1;
            }
          }else if(SDL_strcmp(tok,"text_col_dark") == 0){
            tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string
            SDL_strlcpy(str2,tok,255);
            tok = SDL_strtok_r(str2,",",&saveptr);
            if(tok!=NULL){
              dat->rules.themeRules.textColNormal[UITHEME_DARK].r = (Uint8)floor(atof(tok)*255.0);
              tok = SDL_strtok_r(NULL,",",&saveptr);
              if(tok!=NULL){
                dat->rules.themeRules.textColNormal[UITHEME_DARK].g = (Uint8)floor(atof(tok)*255.0);
                tok = SDL_strtok_r(NULL,",",&saveptr);
                if(tok!=NULL){
                  dat->rules.themeRules.textColNormal[UITHEME_DARK].b = (Uint8)floor(atof(tok)*255.0);
                  dat->rules.themeRules.textColNormal[UITHEME_DARK].a = 255;
                }else{
                  SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse text_col_darkmode color string in file: %s.\n",filePath);
                  return -1;
                }
              }else{
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse text_col_darkmode color string in file: %s.\n",filePath);
                return -1;
              }
            }else{
              SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse text_col_darkmode color string in file: %s.\n",filePath);
              return -1;
            }
						//SDL_Log("Parsed dark mode text color.\n");
          }else if(SDL_strcmp(tok,"text_col_inactive") == 0){
            tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string
            SDL_strlcpy(str2,tok,255);
            tok = SDL_strtok_r(str2,",",&saveptr);
            if(tok!=NULL){
              dat->rules.themeRules.textColInactive[UITHEME_LIGHT].r = (Uint8)floor(atof(tok)*255.0);
              tok = SDL_strtok_r(NULL,",",&saveptr);
              if(tok!=NULL){
                dat->rules.themeRules.textColInactive[UITHEME_LIGHT].g = (Uint8)floor(atof(tok)*255.0);
                tok = SDL_strtok_r(NULL,",",&saveptr);
                if(tok!=NULL){
                  dat->rules.themeRules.textColInactive[UITHEME_LIGHT].b = (Uint8)floor(atof(tok)*255.0);
                  dat->rules.themeRules.textColInactive[UITHEME_LIGHT].a = 255;
                }else{
                  SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse text_col_inactive color string in file: %s.\n",filePath);
                  return -1;
                }
              }else{
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse text_col_inactive color string in file: %s.\n",filePath);
                return -1;
              }
            }else{
              SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse text_col_inactive color string in file: %s.\n",filePath);
              return -1;
            }
          }else if(SDL_strcmp(tok,"text_col_inactive_dark") == 0){
            tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string
            SDL_strlcpy(str2,tok,255);
            tok = SDL_strtok_r(str2,",",&saveptr);
            if(tok!=NULL){
              dat->rules.themeRules.textColInactive[UITHEME_DARK].r = (Uint8)floor(atof(tok)*255.0);
              tok = SDL_strtok_r(NULL,",",&saveptr);
              if(tok!=NULL){
                dat->rules.themeRules.textColInactive[UITHEME_DARK].g = (Uint8)floor(atof(tok)*255.0);
                tok = SDL_strtok_r(NULL,",",&saveptr);
                if(tok!=NULL){
                  dat->rules.themeRules.textColInactive[UITHEME_DARK].b = (Uint8)floor(atof(tok)*255.0);
                  dat->rules.themeRules.textColInactive[UITHEME_DARK].a = 255;
                }else{
                  SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse text_col_inactive color string in file: %s.\n",filePath);
                  return -1;
                }
              }else{
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse text_col_inactive color string in file: %s.\n",filePath);
                return -1;
              }
            }else{
              SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse text_col_inactive color string in file: %s.\n",filePath);
              return -1;
            }
          }else if(SDL_strcmp(tok,"mod_col_mouseover") == 0){
            tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string
            SDL_strlcpy(str2,tok,255);
            tok = SDL_strtok_r(str2,",",&saveptr);
            if(tok!=NULL){
              dat->rules.themeRules.modMouseOverCol[UITHEME_LIGHT].r = (float)SDL_atof(tok);
              tok = SDL_strtok_r(NULL,",",&saveptr);
              if(tok!=NULL){
                dat->rules.themeRules.modMouseOverCol[UITHEME_LIGHT].g = (float)SDL_atof(tok);
                tok = SDL_strtok_r(NULL,",",&saveptr);
                if(tok!=NULL){
                  dat->rules.themeRules.modMouseOverCol[UITHEME_LIGHT].b = (float)SDL_atof(tok);
                  dat->rules.themeRules.modMouseOverCol[UITHEME_LIGHT].a = 1.0f;
                }else{
                  SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse mod_col_mouseover color string in file: %s.\n",filePath);
                  return -1;
                }
              }else{
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse mod_col_mouseover color string in file: %s.\n",filePath);
                return -1;
              }
            }else{
              SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse mod_col_mouseover color string in file: %s.\n",filePath);
              return -1;
            }
          }else if(SDL_strcmp(tok,"mod_col_mouseover_dark") == 0){
            tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string
            SDL_strlcpy(str2,tok,255);
            tok = SDL_strtok_r(str2,",",&saveptr);
            if(tok!=NULL){
              dat->rules.themeRules.modMouseOverCol[UITHEME_DARK].r = (float)SDL_atof(tok);
              tok = SDL_strtok_r(NULL,",",&saveptr);
              if(tok!=NULL){
                dat->rules.themeRules.modMouseOverCol[UITHEME_DARK].g = (float)SDL_atof(tok);
                tok = SDL_strtok_r(NULL,",",&saveptr);
                if(tok!=NULL){
                  dat->rules.themeRules.modMouseOverCol[UITHEME_DARK].b = (float)SDL_atof(tok);
                  dat->rules.themeRules.modMouseOverCol[UITHEME_DARK].a = 1.0f;
                }else{
                  SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse mod_col_mouseover_dark color string in file: %s.\n",filePath);
                  return -1;
                }
              }else{
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse mod_col_mouseover_dark color string in file: %s.\n",filePath);
                return -1;
              }
            }else{
              SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse mod_col_mouseover_dark color string in file: %s.\n",filePath);
              return -1;
            }
          }else if(SDL_strcmp(tok,"mod_col_selected") == 0){
            tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string
            SDL_strlcpy(str2,tok,255);
            tok = SDL_strtok_r(str2,",",&saveptr);
            if(tok!=NULL){
              dat->rules.themeRules.modSelectedCol[UITHEME_LIGHT].r = (float)SDL_atof(tok);
              tok = SDL_strtok_r(NULL,",",&saveptr);
              if(tok!=NULL){
                dat->rules.themeRules.modSelectedCol[UITHEME_LIGHT].g = (float)SDL_atof(tok);
                tok = SDL_strtok_r(NULL,",",&saveptr);
                if(tok!=NULL){
                  dat->rules.themeRules.modSelectedCol[UITHEME_LIGHT].b = (float)SDL_atof(tok);
                  dat->rules.themeRules.modSelectedCol[UITHEME_LIGHT].a = 1.0f;
                }else{
                  SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse mod_col_selected color string in file: %s.\n",filePath);
                  return -1;
                }
              }else{
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse mod_col_selected color string in file: %s.\n",filePath);
                return -1;
              }
            }else{
              SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse mod_col_selected color string in file: %s.\n",filePath);
              return -1;
            }
          }else if(SDL_strcmp(tok,"mod_col_selected_dark") == 0){
            tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string
            SDL_strlcpy(str2,tok,255);
            tok = SDL_strtok_r(str2,",",&saveptr);
            if(tok!=NULL){
              dat->rules.themeRules.modSelectedCol[UITHEME_DARK].r = (float)SDL_atof(tok);
              tok = SDL_strtok_r(NULL,",",&saveptr);
              if(tok!=NULL){
                dat->rules.themeRules.modSelectedCol[UITHEME_DARK].g = (float)SDL_atof(tok);
                tok = SDL_strtok_r(NULL,",",&saveptr);
                if(tok!=NULL){
                  dat->rules.themeRules.modSelectedCol[UITHEME_DARK].b = (float)SDL_atof(tok);
                  dat->rules.themeRules.modSelectedCol[UITHEME_DARK].a = 1.0f;
                }else{
                  SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse mod_col_selected_dark color string in file: %s.\n",filePath);
                  return -1;
                }
              }else{
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse mod_col_selected_dark color string in file: %s.\n",filePath);
                return -1;
              }
            }else{
              SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse mod_col_selected_dark color string in file: %s.\n",filePath);
              return -1;
            }
          }else if(SDL_strcmp(tok,"mod_col_selected_and_mouseover") == 0){
            tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string
            SDL_strlcpy(str2,tok,255);
            tok = SDL_strtok_r(str2,",",&saveptr);
            if(tok!=NULL){
              dat->rules.themeRules.modSelectedAndMouseOverCol[UITHEME_LIGHT].r = (float)SDL_atof(tok);
              tok = SDL_strtok_r(NULL,",",&saveptr);
              if(tok!=NULL){
                dat->rules.themeRules.modSelectedAndMouseOverCol[UITHEME_LIGHT].g = (float)SDL_atof(tok);
                tok = SDL_strtok_r(NULL,",",&saveptr);
                if(tok!=NULL){
                  dat->rules.themeRules.modSelectedAndMouseOverCol[UITHEME_LIGHT].b = (float)SDL_atof(tok);
                  dat->rules.themeRules.modSelectedAndMouseOverCol[UITHEME_LIGHT].a = 1.0f;
                }else{
                  SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse mod_col_selected_and_mouseover color string in file: %s.\n",filePath);
                  return -1;
                }
              }else{
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse mod_col_selected_and_mouseover color string in file: %s.\n",filePath);
                return -1;
              }
            }else{
              SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse mod_col_selected_and_mouseover color string in file: %s.\n",filePath);
              return -1;
            }
          }else if(SDL_strcmp(tok,"mod_col_selected_and_mouseover_dark") == 0){
            tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string
            SDL_strlcpy(str2,tok,255);
            tok = SDL_strtok_r(str2,",",&saveptr);
            if(tok!=NULL){
              dat->rules.themeRules.modSelectedAndMouseOverCol[UITHEME_DARK].r = (float)SDL_atof(tok);
              tok = SDL_strtok_r(NULL,",",&saveptr);
              if(tok!=NULL){
                dat->rules.themeRules.modSelectedAndMouseOverCol[UITHEME_DARK].g = (float)SDL_atof(tok);
                tok = SDL_strtok_r(NULL,",",&saveptr);
                if(tok!=NULL){
                  dat->rules.themeRules.modSelectedAndMouseOverCol[UITHEME_DARK].b = (float)SDL_atof(tok);
                  dat->rules.themeRules.modSelectedAndMouseOverCol[UITHEME_DARK].a = 1.0f;
                }else{
                  SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse mod_col_selected_and_mouseover_dark color string in file: %s.\n",filePath);
                  return -1;
                }
              }else{
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse mod_col_selected_and_mouseover_dark color string in file: %s.\n",filePath);
                return -1;
              }
            }else{
              SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse mod_col_selected_and_mouseover_dark color string in file: %s.\n",filePath);
              return -1;
            }
          }else if(SDL_strcmp(tok,"menu_col_mouseover") == 0){
            tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string
            SDL_strlcpy(str2,tok,255);
            tok = SDL_strtok_r(str2,",",&saveptr);
            if(tok!=NULL){
              dat->rules.themeRules.menuMouseOverCol[UITHEME_LIGHT].r = (float)SDL_atof(tok);
              tok = SDL_strtok_r(NULL,",",&saveptr);
              if(tok!=NULL){
                dat->rules.themeRules.menuMouseOverCol[UITHEME_LIGHT].g = (float)SDL_atof(tok);
                tok = SDL_strtok_r(NULL,",",&saveptr);
                if(tok!=NULL){
                  dat->rules.themeRules.menuMouseOverCol[UITHEME_LIGHT].b = (float)SDL_atof(tok);
                  dat->rules.themeRules.menuMouseOverCol[UITHEME_LIGHT].a = 1.0f;
                }else{
                  SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse menu_col_mouseover color string in file: %s.\n",filePath);
                  return -1;
                }
              }else{
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse menu_col_mouseover color string in file: %s.\n",filePath);
                return -1;
              }
            }else{
              SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse menu_col_mouseover color string in file: %s.\n",filePath);
              return -1;
            }
          }else if(SDL_strcmp(tok,"menu_col_selected") == 0){
            tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string
            SDL_strlcpy(str2,tok,255);
            tok = SDL_strtok_r(str2,",",&saveptr);
            if(tok!=NULL){
              dat->rules.themeRules.menuSelectedCol[UITHEME_LIGHT].r = (float)SDL_atof(tok);
              tok = SDL_strtok_r(NULL,",",&saveptr);
              if(tok!=NULL){
                dat->rules.themeRules.menuSelectedCol[UITHEME_LIGHT].g = (float)SDL_atof(tok);
                tok = SDL_strtok_r(NULL,",",&saveptr);
                if(tok!=NULL){
                  dat->rules.themeRules.menuSelectedCol[UITHEME_LIGHT].b = (float)SDL_atof(tok);
                  dat->rules.themeRules.menuSelectedCol[UITHEME_LIGHT].a = 1.0f;
                }else{
                  SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse menu_col_selected color string in file: %s.\n",filePath);
                  return -1;
                }
              }else{
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse menu_col_selected color string in file: %s.\n",filePath);
                return -1;
              }
            }else{
              SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse menu_col_selected color string in file: %s.\n",filePath);
              return -1;
            }
          }else if(SDL_strcmp(tok,"menu_col_selected_and_mouseover") == 0){
            tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string
            SDL_strlcpy(str2,tok,255);
            tok = SDL_strtok_r(str2,",",&saveptr);
            if(tok!=NULL){
              dat->rules.themeRules.menuSelectedAndMouseOverCol[UITHEME_LIGHT].r = (float)SDL_atof(tok);
              tok = SDL_strtok_r(NULL,",",&saveptr);
              if(tok!=NULL){
                dat->rules.themeRules.menuSelectedAndMouseOverCol[UITHEME_LIGHT].g = (float)SDL_atof(tok);
                tok = SDL_strtok_r(NULL,",",&saveptr);
                if(tok!=NULL){
                  dat->rules.themeRules.menuSelectedAndMouseOverCol[UITHEME_LIGHT].b = (float)SDL_atof(tok);
                  dat->rules.themeRules.menuSelectedAndMouseOverCol[UITHEME_LIGHT].a = 1.0f;
                }else{
                  SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse menu_col_selected_and_mouseover color string in file: %s.\n",filePath);
                  return -1;
                }
              }else{
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse menu_col_selected_and_mouseover color string in file: %s.\n",filePath);
                return -1;
              }
            }else{
              SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse menu_col_selected_and_mouseover color string in file: %s.\n",filePath);
              return -1;
            }
          }else if(SDL_strcmp(tok,"menu_col_mouseover_dark") == 0){
            tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string
            SDL_strlcpy(str2,tok,255);
            tok = SDL_strtok_r(str2,",",&saveptr);
            if(tok!=NULL){
              dat->rules.themeRules.menuMouseOverCol[UITHEME_DARK].r = (float)SDL_atof(tok);
              tok = SDL_strtok_r(NULL,",",&saveptr);
              if(tok!=NULL){
                dat->rules.themeRules.menuMouseOverCol[UITHEME_DARK].g = (float)SDL_atof(tok);
                tok = SDL_strtok_r(NULL,",",&saveptr);
                if(tok!=NULL){
                  dat->rules.themeRules.menuMouseOverCol[UITHEME_DARK].b = (float)SDL_atof(tok);
                  dat->rules.themeRules.menuMouseOverCol[UITHEME_DARK].a = 1.0f;
                }else{
                  SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse menu_col_mouseover_dark color string in file: %s.\n",filePath);
                  return -1;
                }
              }else{
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse menu_col_mouseover_dark color string in file: %s.\n",filePath);
                return -1;
              }
            }else{
              SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse menu_col_mouseover_dark color string in file: %s.\n",filePath);
              return -1;
            }
          }else if(SDL_strcmp(tok,"menu_col_selected_dark") == 0){
            tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string
            SDL_strlcpy(str2,tok,255);
            tok = SDL_strtok_r(str2,",",&saveptr);
            if(tok!=NULL){
              dat->rules.themeRules.menuSelectedCol[UITHEME_DARK].r = (float)SDL_atof(tok);
              tok = SDL_strtok_r(NULL,",",&saveptr);
              if(tok!=NULL){
                dat->rules.themeRules.menuSelectedCol[UITHEME_DARK].g = (float)SDL_atof(tok);
                tok = SDL_strtok_r(NULL,",",&saveptr);
                if(tok!=NULL){
                  dat->rules.themeRules.menuSelectedCol[UITHEME_DARK].b = (float)SDL_atof(tok);
                  dat->rules.themeRules.menuSelectedCol[UITHEME_DARK].a = 1.0f;
                }else{
                  SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse menu_col_selected_dark color string in file: %s.\n",filePath);
                  return -1;
                }
              }else{
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse menu_col_selected_dark color string in file: %s.\n",filePath);
                return -1;
              }
            }else{
              SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse menu_col_selected_dark color string in file: %s.\n",filePath);
              return -1;
            }
          }else if(SDL_strcmp(tok,"menu_col_selected_and_mouseover_dark") == 0){
            tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string
            SDL_strlcpy(str2,tok,255);
            tok = SDL_strtok_r(str2,",",&saveptr);
            if(tok!=NULL){
              dat->rules.themeRules.menuSelectedAndMouseOverCol[UITHEME_DARK].r = (float)SDL_atof(tok);
              tok = SDL_strtok_r(NULL,",",&saveptr);
              if(tok!=NULL){
                dat->rules.themeRules.menuSelectedAndMouseOverCol[UITHEME_DARK].g = (float)SDL_atof(tok);
                tok = SDL_strtok_r(NULL,",",&saveptr);
                if(tok!=NULL){
                  dat->rules.themeRules.menuSelectedAndMouseOverCol[UITHEME_DARK].b = (float)SDL_atof(tok);
                  dat->rules.themeRules.menuSelectedAndMouseOverCol[UITHEME_DARK].a = 1.0f;
                }else{
                  SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse menu_col_selected_and_mouseover_dark color string in file: %s.\n",filePath);
                  return -1;
                }
              }else{
                SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse menu_col_selected_and_mouseover_dark color string in file: %s.\n",filePath);
                return -1;
              }
            }else{
              SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"could not parse menu_col_selected_and_mouseover_dark color string in file: %s.\n",filePath);
              return -1;
            }
          }else{
						SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"unknown app rule (%s).\n",tok);
						return -1;
					}
        }
      }
    }
  }else{
    SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"cannot open file %s\n",filePath);
    return -1;
  }
  fclose(inp);

  //setup string ids for mandatory localization strings
  dat->locStringIDs[LOCSTR_APPLY] = (uint16_t)nameToAssetID("apply",stringIDmap);
  dat->locStringIDs[LOCSTR_CANCEL] = (uint16_t)nameToAssetID("cancel",stringIDmap);
  dat->locStringIDs[LOCSTR_OK] = (uint16_t)nameToAssetID("ok",stringIDmap);
  dat->locStringIDs[LOCSTR_NODB] = (uint16_t)nameToAssetID("no_db",stringIDmap);
	dat->locStringIDs[LOCSTR_GM_STATE] = (uint16_t)nameToAssetID("gm_state",stringIDmap);
	dat->locStringIDs[LOCSTR_QALPHA] = (uint16_t)nameToAssetID("qalpha",stringIDmap);
	dat->locStringIDs[LOCSTR_QBETAMINUS] = (uint16_t)nameToAssetID("q_betaminus",stringIDmap);
	dat->locStringIDs[LOCSTR_QBETAPLUS] = (uint16_t)nameToAssetID("q_betaplus",stringIDmap);
	dat->locStringIDs[LOCSTR_QEC] = (uint16_t)nameToAssetID("q_ec",stringIDmap);
	dat->locStringIDs[LOCSTR_QP] = (uint16_t)nameToAssetID("q_p",stringIDmap);
	dat->locStringIDs[LOCSTR_QN] = (uint16_t)nameToAssetID("q_n",stringIDmap);
	dat->locStringIDs[LOCSTR_SP] = (uint16_t)nameToAssetID("protonsep_energy",stringIDmap);
	dat->locStringIDs[LOCSTR_SN] = (uint16_t)nameToAssetID("neutronsep_energy",stringIDmap);
	dat->locStringIDs[LOCSTR_SP_LONG] = (uint16_t)nameToAssetID("protonsep_energy_long",stringIDmap);
	dat->locStringIDs[LOCSTR_SN_LONG] = (uint16_t)nameToAssetID("neutronsep_energy_long",stringIDmap);
	dat->locStringIDs[LOCSTR_SA_LONG] = (uint16_t)nameToAssetID("alphasep_energy_long",stringIDmap);
	dat->locStringIDs[LOCSTR_PARENTDECAY_LONG] = (uint16_t)nameToAssetID("parentdecay_long",stringIDmap);
	dat->locStringIDs[LOCSTR_ATOMIC_MASS] = (uint16_t)nameToAssetID("atomic_mass",stringIDmap);
	dat->locStringIDs[LOCSTR_MASS_UNKNOWN] = (uint16_t)nameToAssetID("mass_unknown",stringIDmap);
	dat->locStringIDs[LOCSTR_GROUND_STATE] = (uint16_t)nameToAssetID("ground_state",stringIDmap);
	dat->locStringIDs[LOCSTR_ELEM_TYPE] = (uint16_t)nameToAssetID("element_type",stringIDmap);
	dat->locStringIDs[LOCSTR_ELEMTYPE_NONELEMENT] = (uint16_t)nameToAssetID("elemtype_nonelement",stringIDmap);
	dat->locStringIDs[LOCSTR_ELEMTYPE_NONMETAL] = (uint16_t)nameToAssetID("elemtype_nonmetal",stringIDmap);
	dat->locStringIDs[LOCSTR_ELEMTYPE_ALKALI] = (uint16_t)nameToAssetID("elemtype_alkali",stringIDmap);
	dat->locStringIDs[LOCSTR_ELEMTYPE_ALKALIEARTH] = (uint16_t)nameToAssetID("elemtype_alkaliearth",stringIDmap);
	dat->locStringIDs[LOCSTR_ELEMTYPE_TRANSITIONMETAL] = (uint16_t)nameToAssetID("elemtype_transitionmetal",stringIDmap);
	dat->locStringIDs[LOCSTR_ELEMTYPE_METAL] = (uint16_t)nameToAssetID("elemtype_metal",stringIDmap);
	dat->locStringIDs[LOCSTR_ELEMTYPE_HALOGEN] = (uint16_t)nameToAssetID("elemtype_halogen",stringIDmap);
	dat->locStringIDs[LOCSTR_ELEMTYPE_NOBLEGAS] = (uint16_t)nameToAssetID("elemtype_noblegas",stringIDmap);
	dat->locStringIDs[LOCSTR_ELEMTYPE_LANTHANIDE] = (uint16_t)nameToAssetID("elemtype_lanthanide",stringIDmap);
	dat->locStringIDs[LOCSTR_ELEMTYPE_ACTINIDE] = (uint16_t)nameToAssetID("elemtype_actinide",stringIDmap);
	dat->locStringIDs[LOCSTR_ELEMTYPE_SUPERHEAVY] = (uint16_t)nameToAssetID("elemtype_superheavy",stringIDmap);
	dat->locStringIDs[LOCSTR_UNKNOWN] = (uint16_t)nameToAssetID("unknown",stringIDmap);
	dat->locStringIDs[LOCSTR_LEVELINFO_HEADER] = (uint16_t)nameToAssetID("level_info_header",stringIDmap);
	dat->locStringIDs[LOCSTR_ENERGY_KEV] = (uint16_t)nameToAssetID("energy_kev",stringIDmap);
	dat->locStringIDs[LOCSTR_JPI] = (uint16_t)nameToAssetID("jpi",stringIDmap);
	dat->locStringIDs[LOCSTR_HALFLIFE] = (uint16_t)nameToAssetID("halflife",stringIDmap);
	dat->locStringIDs[LOCSTR_LIFETIME] = (uint16_t)nameToAssetID("lifetime",stringIDmap);
	dat->locStringIDs[LOCSTR_DECAYMODE] = (uint16_t)nameToAssetID("decay_mode",stringIDmap);
	dat->locStringIDs[LOCSTR_ENERGY_GAMMA] = (uint16_t)nameToAssetID("energy_gamma",stringIDmap);
	dat->locStringIDs[LOCSTR_INTENSITY_GAMMA] = (uint16_t)nameToAssetID("intensity_gamma",stringIDmap);
	dat->locStringIDs[LOCSTR_ICC_GAMMA] = (uint16_t)nameToAssetID("icc_gamma",stringIDmap);
	dat->locStringIDs[LOCSTR_MIXING_GAMMA] = (uint16_t)nameToAssetID("mixing_gamma",stringIDmap);
	dat->locStringIDs[LOCSTR_MULTIPOLARITY_GAMMA] = (uint16_t)nameToAssetID("multipolarity_gamma",stringIDmap);
	dat->locStringIDs[LOCSTR_FINALLEVEL] = (uint16_t)nameToAssetID("final_level",stringIDmap);
	dat->locStringIDs[LOCSTR_PROTONSDESC] = (uint16_t)nameToAssetID("protons_desc",stringIDmap);
	dat->locStringIDs[LOCSTR_NEUTRONSDESC] = (uint16_t)nameToAssetID("neutrons_desc",stringIDmap);
	dat->locStringIDs[LOCSTR_NOTNATURAL] = (uint16_t)nameToAssetID("not_natural",stringIDmap);
	dat->locStringIDs[LOCSTR_ALLLEVELS] = (uint16_t)nameToAssetID("all_levels",stringIDmap);
	dat->locStringIDs[LOCSTR_BACKTOSUMMARY] = (uint16_t)nameToAssetID("back_to_summary",stringIDmap);
	dat->locStringIDs[LOCSTR_ALLREACTIONS] = (uint16_t)nameToAssetID("all_reactions",stringIDmap);
	dat->locStringIDs[LOCSTR_MENUITEM_PREFS] = (uint16_t)nameToAssetID("menuitem_preferences",stringIDmap);
	dat->locStringIDs[LOCSTR_MENUITEM_SCREENSHOT] = (uint16_t)nameToAssetID("menuitem_screenshot",stringIDmap);
	dat->locStringIDs[LOCSTR_MENUITEM_ABOUT] = (uint16_t)nameToAssetID("menuitem_about",stringIDmap);
	dat->locStringIDs[LOCSTR_ABOUTSTR_VERSION] = (uint16_t)nameToAssetID("about_string_version",stringIDmap);
	dat->locStringIDs[LOCSTR_ABOUTSTR_1] = (uint16_t)nameToAssetID("about_string_1",stringIDmap);
	dat->locStringIDs[LOCSTR_ABOUTSTR_2] = (uint16_t)nameToAssetID("about_string_2",stringIDmap);
	dat->locStringIDs[LOCSTR_ABOUTSTR_3] = (uint16_t)nameToAssetID("about_string_3",stringIDmap);
	dat->locStringIDs[LOCSTR_ABOUTSTR_4] = (uint16_t)nameToAssetID("about_string_4",stringIDmap);
	dat->locStringIDs[LOCSTR_SL_HOYLE] = (uint16_t)nameToAssetID("sl_hoyle",stringIDmap);
	dat->locStringIDs[LOCSTR_SL_NATURALLYOCCURINGISOMER] = (uint16_t)nameToAssetID("sl_naturallyoccuringisomer",stringIDmap);
	dat->locStringIDs[LOCSTR_SL_CLOCKISOMER] = (uint16_t)nameToAssetID("sl_clockisomer",stringIDmap);
	dat->locStringIDs[LOCSTR_SL_SPECTMEDICAL] = (uint16_t)nameToAssetID("sl_spectmedical",stringIDmap);
	dat->locStringIDs[LOCSTR_SL_E6ISOMER] = (uint16_t)nameToAssetID("sl_e6isomer",stringIDmap);
	dat->locStringIDs[LOCSTR_SL_PDECAYISOMER] = (uint16_t)nameToAssetID("sl_pdecayisomer",stringIDmap);
	dat->locStringIDs[LOCSTR_PREF_SHELLCLOSURE] = (uint16_t)nameToAssetID("pref_shellclosure",stringIDmap);
	dat->locStringIDs[LOCSTR_PREF_LIFETIME] = (uint16_t)nameToAssetID("pref_lifetime",stringIDmap);
	dat->locStringIDs[LOCSTR_PREF_LEVELLIST_HEADER] = (uint16_t)nameToAssetID("pref_levellist_header",stringIDmap);
	dat->locStringIDs[LOCSTR_PREF_LEVELLIST_SEPARATION] = (uint16_t)nameToAssetID("pref_levellist_separation",stringIDmap);
	dat->locStringIDs[LOCSTR_PREF_LEVELLIST_THRESHOLD] = (uint16_t)nameToAssetID("pref_levellist_threshold",stringIDmap);
	dat->locStringIDs[LOCSTR_PREF_LEVELLIST_COMMENTS] = (uint16_t)nameToAssetID("pref_levellist_comments",stringIDmap);
	dat->locStringIDs[LOCSTR_PREF_UIANIM] = (uint16_t)nameToAssetID("pref_ui_animations",stringIDmap);
	dat->locStringIDs[LOCSTR_CHARTVIEW_MENUTITLE] = (uint16_t)nameToAssetID("chartview_menu_title",stringIDmap);
	dat->locStringIDs[LOCSTR_CHARTVIEW_LIFETIME] = (uint16_t)nameToAssetID("chartview_lifetime",stringIDmap);
	dat->locStringIDs[LOCSTR_CHARTVIEW_HALFLIFE] = (uint16_t)nameToAssetID("chartview_halflife",stringIDmap);
	dat->locStringIDs[LOCSTR_CHARTVIEW_DECAYMODE] = (uint16_t)nameToAssetID("chartview_decaymode",stringIDmap);
	dat->locStringIDs[LOCSTR_CHARTVIEW_2PLUS] = (uint16_t)nameToAssetID("chartview_2plus",stringIDmap);
	dat->locStringIDs[LOCSTR_CHARTVIEW_R42] = (uint16_t)nameToAssetID("chartview_r42",stringIDmap);
	dat->locStringIDs[LOCSTR_CHARTVIEW_BETA2] = (uint16_t)nameToAssetID("chartview_beta2",stringIDmap);
	dat->locStringIDs[LOCSTR_CHARTVIEW_0PLUS] = (uint16_t)nameToAssetID("chartview_0plus",stringIDmap);
	dat->locStringIDs[LOCSTR_CHARTVIEW_SPIN] = (uint16_t)nameToAssetID("chartview_spin",stringIDmap);
	dat->locStringIDs[LOCSTR_CHARTVIEW_PARITY] = (uint16_t)nameToAssetID("chartview_parity",stringIDmap);
	dat->locStringIDs[LOCSTR_CHARTVIEW_BEA] = (uint16_t)nameToAssetID("chartview_beA",stringIDmap);
	dat->locStringIDs[LOCSTR_CHARTVIEW_SN] = (uint16_t)nameToAssetID("chartview_sn",stringIDmap);
	dat->locStringIDs[LOCSTR_CHARTVIEW_SP] = (uint16_t)nameToAssetID("chartview_sp",stringIDmap);
	dat->locStringIDs[LOCSTR_CHARTVIEW_QALPHA] = (uint16_t)nameToAssetID("chartview_qalpha",stringIDmap);
	dat->locStringIDs[LOCSTR_CHARTVIEW_QBETA] = (uint16_t)nameToAssetID("chartview_qbeta",stringIDmap);
	dat->locStringIDs[LOCSTR_CHARTVIEW_QBETAPLUS] = (uint16_t)nameToAssetID("chartview_qbetaplus",stringIDmap);
	dat->locStringIDs[LOCSTR_CHARTVIEW_QEC] = (uint16_t)nameToAssetID("chartview_qec",stringIDmap);
	dat->locStringIDs[LOCSTR_CHARTVIEW_NUMLVLS] = (uint16_t)nameToAssetID("chartview_num_levels",stringIDmap);
	dat->locStringIDs[LOCSTR_CHARTVIEW_NUMISOMERS] = (uint16_t)nameToAssetID("chartview_num_isomers",stringIDmap);
	dat->locStringIDs[LOCSTR_CHARTVIEW_NUMISOMERS_1MIN] = (uint16_t)nameToAssetID("chartview_num_isomers_1min",stringIDmap);
	dat->locStringIDs[LOCSTR_CHARTVIEW_NUMBETADCY] = (uint16_t)nameToAssetID("chartview_num_betadec",stringIDmap);
	dat->locStringIDs[LOCSTR_CHARTVIEW_NUMPARTDCY] = (uint16_t)nameToAssetID("chartview_num_partdec",stringIDmap);
	dat->locStringIDs[LOCSTR_CHARTVIEW_UNKNOWN_ENERGY] = (uint16_t)nameToAssetID("chartview_unknown_energy",stringIDmap);
	dat->locStringIDs[LOCSTR_CONTEXT_COPY] = (uint16_t)nameToAssetID("context_copy",stringIDmap);
	dat->locStringIDs[LOCSTR_CONTEXT_COPYTEXT] = (uint16_t)nameToAssetID("context_copytext",stringIDmap);
	dat->locStringIDs[LOCSTR_CONTEXT_COPY_NUCLNAME] = (uint16_t)nameToAssetID("context_copy_nuclname",stringIDmap);
	dat->locStringIDs[LOCSTR_CONTEXT_COPY_NUCLINFO] = (uint16_t)nameToAssetID("context_copy_nuclinfo",stringIDmap);
	dat->locStringIDs[LOCSTR_CONTEXT_COPY_COMMENT] = (uint16_t)nameToAssetID("context_copy_comment",stringIDmap);
	dat->locStringIDs[LOCSTR_SEARCH_PLACEHOLDER] = (uint16_t)nameToAssetID("search_placeholder",stringIDmap);
	dat->locStringIDs[LOCSTR_SEARCH_PLACEHOLDER_LEVELINFO] = (uint16_t)nameToAssetID("search_placeholder_levelinfo",stringIDmap);
	dat->locStringIDs[LOCSTR_SEARCHRES_NUCLIDE] = (uint16_t)nameToAssetID("search_result_nuclide",stringIDmap);
	dat->locStringIDs[LOCSTR_SEARCHRES_EGAMMA] = (uint16_t)nameToAssetID("search_result_egamma",stringIDmap);
	dat->locStringIDs[LOCSTR_SEARCHRES_ELEVEL] = (uint16_t)nameToAssetID("search_result_elevel",stringIDmap);
	dat->locStringIDs[LOCSTR_SEARCHRES_ELEVELDIFF] = (uint16_t)nameToAssetID("search_result_elevel_diff",stringIDmap);
	dat->locStringIDs[LOCSTR_SEARCHRES_GAMMACASCADE] = (uint16_t)nameToAssetID("search_result_gammacascade",stringIDmap);
	dat->locStringIDs[LOCSTR_SEARCHRES_HALFLIFE] = (uint16_t)nameToAssetID("search_result_halflife",stringIDmap);
	dat->locStringIDs[LOCSTR_SEARCHRES_LIFETIME] = (uint16_t)nameToAssetID("search_result_lifetime",stringIDmap);
	dat->locStringIDs[LOCSTR_SINGLE_ESCAPE] = (uint16_t)nameToAssetID("single_escape",stringIDmap);
	dat->locStringIDs[LOCSTR_DOUBLE_ESCAPE] = (uint16_t)nameToAssetID("double_escape",stringIDmap);
	dat->locStringIDs[LOCSTR_CLICKACTION_GOTOLEVEL] = (uint16_t)nameToAssetID("clickaction_goto_level",stringIDmap);
	dat->locStringIDs[LOCSTR_CLICKACTION_GOTODAUGHTER] = (uint16_t)nameToAssetID("clickaction_goto_daughter",stringIDmap);
	dat->locStringIDs[LOCSTR_CLICKACTION_SHOWCOINC] = (uint16_t)nameToAssetID("clickaction_show_coinc",stringIDmap);
	dat->locStringIDs[LOCSTR_CLICKACTION_SHOWSAMEJPI] = (uint16_t)nameToAssetID("clickaction_show_same_jpi",stringIDmap);
	dat->locStringIDs[LOCSTR_PREF_UISCALE] = (uint16_t)nameToAssetID("interface_size",stringIDmap);
	dat->locStringIDs[LOCSTR_SMALL] = (uint16_t)nameToAssetID("small",stringIDmap);
	dat->locStringIDs[LOCSTR_LARGE] = (uint16_t)nameToAssetID("large",stringIDmap);
	dat->locStringIDs[LOCSTR_HUGE] = (uint16_t)nameToAssetID("huge",stringIDmap);
	dat->locStringIDs[LOCSTR_DEFAULT] = (uint16_t)nameToAssetID("default",stringIDmap);
	dat->locStringIDs[LOCSTR_PREF_UITHEME] = (uint16_t)nameToAssetID("interface_style",stringIDmap);
	dat->locStringIDs[LOCSTR_LIGHT] = (uint16_t)nameToAssetID("light",stringIDmap);
	dat->locStringIDs[LOCSTR_DARK] = (uint16_t)nameToAssetID("dark",stringIDmap);
	dat->locStringIDs[LOCSTR_PREF_REACTIONMODE] = (uint16_t)nameToAssetID("reaction_mode",stringIDmap);
	dat->locStringIDs[LOCSTR_PREF_REACTIONMODE_EXCLUDE] = (uint16_t)nameToAssetID("reactionmode_exclude",stringIDmap);
	dat->locStringIDs[LOCSTR_PREF_REACTIONMODE_HIGHLIGHT] = (uint16_t)nameToAssetID("reactionmode_highlight",stringIDmap);
	dat->locStringIDs[LOCSTR_LEVELS_BOLDED] = (uint16_t)nameToAssetID("levels_bolded",stringIDmap);
	dat->locStringIDs[LOCSTR_LEVEL] = (uint16_t)nameToAssetID("level",stringIDmap);
	dat->locStringIDs[LOCSTR_ISOMER] = (uint16_t)nameToAssetID("isomer",stringIDmap);
	dat->locStringIDs[LOCSTR_FEEDING] = (uint16_t)nameToAssetID("feeding",stringIDmap);
	dat->locStringIDs[LOCSTR_DECAY] = (uint16_t)nameToAssetID("decay",stringIDmap);
	dat->locStringIDs[LOCSTR_SAME_JPI_AS] = (uint16_t)nameToAssetID("same_jpi_as",stringIDmap);
	dat->locStringIDs[LOCSTR_NUMPROTONS] = (uint16_t)nameToAssetID("num_protons",stringIDmap);
	dat->locStringIDs[LOCSTR_NUMNEUTRONS] = (uint16_t)nameToAssetID("num_neutrons",stringIDmap);
	dat->locStringIDs[LOCSTR_CENTERCHART] = (uint16_t)nameToAssetID("center_chart",stringIDmap);
	dat->locStringIDs[LOCSTR_IS] = (uint16_t)nameToAssetID("is",stringIDmap);
	dat->locStringIDs[LOCSTR_OF] = (uint16_t)nameToAssetID("of",stringIDmap);
	dat->locStringIDs[LOCSTR_ONEARTH] = (uint16_t)nameToAssetID("on_earth",stringIDmap);
	dat->locStringIDs[LOCSTR_ABUNDANCE] = (uint16_t)nameToAssetID("abundance",stringIDmap);

	//set default theme
	dat->rules.themeRules.uiColorTheme = UITHEME_LIGHT;

  return 0; //success

}


//For strings, we supply a map of all the files containing string data
//However, the strings themselves inside these files are mapped in this function
static int parseStrings(app_data *restrict dat, asset_mapping *restrict stringIDmap, const char *appBasePath){
	
  FILE *inp;
  char filePath[536], str[512];
  char *tok;
	char *saveptr = NULL;
  
  SDL_snprintf(filePath,536,"%sdata/strings.txt",appBasePath); //open the string file
  inp = fopen(filePath, "r");
  if(inp!=NULL){
    //SDL_Log("Opened file: %s\n",filePath);
    while(!(feof(inp))){ //go until the end of file is reached
      if(fgets(str,512,inp)!=NULL){
        str[strcspn(str,"\r\n")] = 0; //strips newline characters from the string read by fgets
        if(SDL_strcmp(str,"")!=0){
          tok = SDL_strtok_r(str,"|",&saveptr);
          if(tok!=NULL){
            if(dat->numLocStrings >= LOCSTR_ENUM_LENGTH){
              SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"maximum number of text strings reached (%u), cannot parse file %s\n",LOCSTR_ENUM_LENGTH,filePath);
              return -1;
            }
						//SDL_Log("%i str: %s\n",dat->numLocStrings,str);
            SDL_memcpy(stringIDmap->assetID[dat->numLocStrings],str,256);
            tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string
						if(tok != NULL){
							SDL_memcpy(dat->strings[dat->numLocStrings],tok,255);
            	dat->numLocStrings++;
						}else{
							SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"improperly formatted string in file %s\n",filePath);
            	return -1;
						}
          }else{
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"improperly formatted string in file %s\n",filePath);
            return -1;
          }
        }
      }
    }
  }else{
    SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"cannot open file %s\n",filePath);
    return -1;
  }
  fclose(inp);
  stringIDmap->numAssets = dat->numLocStrings;

  return 0; //success
}

//get the N and Z values from an ENSDF formatted nuclide string like '27AL'
void getENSDFNuclStrNZ(int16_t *N, int16_t *Z, const char *nuclStr){
	
	//SDL_Log("Parsing nucl str: %s\n",nuclStr);
	int16_t A = -1;
	char *tok;
	char *saveptr = NULL;
	char str[256];
	*Z = -1;
	*N = -1;

	//check special cases
	if((SDL_strcmp(nuclStr,"N")==0)||(SDL_strcmp(nuclStr,"n")==0)){
		*Z=0;
		*N=1;
		return;
	}else if(SDL_strcmp(nuclStr,"P")==0){
		*Z=1;
		*N=0;
	}else if(SDL_strcmp(nuclStr,"D")==0){
		*Z=1;
		*N=1;
	}else if(SDL_strcmp(nuclStr,"T")==0){
		*Z=1;
		*N=2;
	}else if(SDL_strcmp(nuclStr,"A")==0){
		*Z=2;
		*N=2;
	}

	//get mass number
	SDL_strlcpy(str,nuclStr,255); //copy the nucleus name
	tok=SDL_strtok_r(str,"ABCDEFGHIJKLMNOPQRSTUVWXYZ",&saveptr);
	if(tok!=NULL){
		A=(int16_t)SDL_atoi(tok);
	}
	
	//get proton number
	SDL_strlcpy(str,nuclStr,255); //copy the nucleus name
	tok=SDL_strtok_r(str,"0123456789",&saveptr);
	if(tok!=NULL){
		if(SDL_strcmp(tok,"NN")==0){
			*Z=0;
			*N=A;
		}else{
			for(int i=1;i<(int)(SDL_strlen(tok));i++){
				tok[i]=(char)SDL_tolower(tok[i]); //elemStrToZ() expects only first character to be uppercase
			}
			*Z=elemStrToZ(tok);
			if(*Z==255){
				*Z=-1; //no element found
			}else if(A>0){
      	*N=A-(*Z); //get neutron number
			}
		}
	}else if(A > 20000){
		//sometimes heavy elements are specified this way in some strings
		//eg. '26710 A DECAY'
		//so return a special value specifying that the result is some unknown
		//heavy nuclide
		*Z=-2;
		*N=-2;
	}
}

//parse reaction strings
//returns the length of the reaction string (0 on failure), 255 if the reaction string should be ignored
uint8_t parseRxn(reaction *rxn, const char *rxnstring, char *ensdfStrBuf, const uint32_t currentBufPos){

	//SDL_Log("Parsing reaction string: %s\n",rxnstring);
	rxn->type = REACTIONTYPE_UNASSIGNED;

	char modRxnStr[MAX_RXN_STRLEN]; //buffers to hold modified reaction strings
	SDL_snprintf(modRxnStr,MAX_RXN_STRLEN,"%s",rxnstring); //by default, just use the reaction string as provided by ENSDF

	//modify string and reaction info as neccessary
	if(SDL_strcmp(rxnstring,"COMMENTS")==0){
		return 255; //unsuccessful, but don't warn
	}else if(SDL_strcmp(rxnstring,"REFERENCES")==0){
		return 255; //unsuccessful, but don't warn
	}else if(SDL_strcmp(rxnstring,"COULOMB EXCITATION")==0){
		SDL_snprintf(modRxnStr,MAX_RXN_STRLEN,"Coulomb Excitation");
		rxn->type = REACTIONTYPE_COULEX;
	}else if(SDL_strncmp(rxnstring,"INELASTIC SCATTERING",20)==0){
		SDL_snprintf(modRxnStr,MAX_RXN_STRLEN,"Inelastic Scattering");
		rxn->type = REACTIONTYPE_INELASTICSCATTERING;
	}else if(SDL_strncmp(rxnstring,"NEUTRON RESONANCES",18)==0){
		SDL_snprintf(modRxnStr,MAX_RXN_STRLEN,"Neutron Resonances");
		rxn->type = REACTIONTYPE_NEUTRONRESONANCES;
	}else if(SDL_strncmp(rxnstring,"MUONIC ATOM",11)==0){
		SDL_snprintf(modRxnStr,MAX_RXN_STRLEN,"Muonic Atom");
		rxn->type = REACTIONTYPE_NEUTRONRESONANCES;
	}else{
		//fix capitalization
		//letters should be lowercase, unless they are first character, or are preceded by a number
		for(uint8_t i=0; i<((uint8_t)SDL_strlen(modRxnStr)); i++){
			if(i>0){
				if(SDL_isalpha(modRxnStr[i])){
					if((!SDL_isdigit(modRxnStr[i-1]))||((i>1)&&(SDL_isalpha(modRxnStr[i-2]) || (((modRxnStr[i]=='N')||(modRxnStr[i]=='P')||(modRxnStr[i]=='A'))&&(!SDL_isdigit(modRxnStr[i-2])))))){
						if((!SDL_isspace(modRxnStr[i-1]))||((i>1)&&(SDL_isalpha(modRxnStr[i-2])))){
							modRxnStr[i] = (char)SDL_tolower(modRxnStr[i]);
						}
					}
				}else if(SDL_isspace(modRxnStr[i])){
					if(modRxnStr[i-1]==')'){
						modRxnStr[i] = '\0'; //terminate string prior to any comments
						break;
					}
				}else if(modRxnStr[i]==':'){
					modRxnStr[i] = '\0'; //terminate string prior to any comments
					break;
				}
			}
		}

		//get rid of trailing commas that appear in some reaction strings
		if(modRxnStr[SDL_strlen(modRxnStr)-1] == ','){
			modRxnStr[SDL_strlen(modRxnStr)-1] = '\0'; //terminate string
		}

		//use find and replace to de-uglify strings
		char *modRxnStrCpy;
		modRxnStrCpy = findReplaceAllUTF8("Decay","decay",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8(" sf d"," SF d",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8(" ec"," ε",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8(" EC"," ε",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8(" 2Ec"," 2ε",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8(" b-"," β-",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8(" 2B-"," 2β-",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8(" b+"," β+",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8("+b+","+β+",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8("a dec","α dec",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8(" it "," IT ",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8(" D)"," days)",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8(" M)"," min)",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8(" S)"," s)",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8(" Ms)"," ms)",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8(" Us)"," μs)",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8(" Ns)"," ns)",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8("mu-","μ-",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8("pi","π",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8(",nug",",ν",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8(",nua",",να",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8(",nu",",ν",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8("(hi,","(HI,",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8("g,g')","γ,γ')",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8("(g,",",(γ,",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8(",g)",",γ)",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8("ag)","a)",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8("ng)","n)",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8("pg)","p)",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8("dg)","d)",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8("eg)","e)",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8("xg)","x)",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8("Cg)","C)",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8("'g)","')",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8("g')","')",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8("(a,","(α,",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8(",pa",",αp",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8(",na",",αn",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8("pa)","αp)",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8("na)","αn)",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8("'a","'α",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8(",2a",",2α",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8(",a",",α",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8("αg)","α)",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8("(k-","(K-",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8("(k+","(K+",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);
		modRxnStrCpy = findReplaceAllUTF8(",,",",",modRxnStr);
		SDL_strlcpy(modRxnStr,modRxnStrCpy,MAX_RXN_STRLEN-1);
		SDL_free(modRxnStrCpy);

		//check for specific decay type reactions
		if(SDL_strstr(modRxnStr," β- decay")!=NULL){
			//SDL_Log("Found beta/EC decay type reaction: %s\n",modRxnStr);
			rxn->type = REACTIONTYPE_BETADECAY_EC;
		}else if(SDL_strstr(modRxnStr," β+ decay")!=NULL){
			//SDL_Log("Found beta/EC decay type reaction: %s\n",modRxnStr);
			rxn->type = REACTIONTYPE_BETADECAY_EC;
		}else if(SDL_strstr(modRxnStr," ε decay")!=NULL){
			//SDL_Log("Found beta/EC decay type reaction: %s\n",modRxnStr);
			rxn->type = REACTIONTYPE_BETADECAY_EC;
		}else if(SDL_strstr(modRxnStr,"decay")!=NULL){
			//SDL_Log("Found other decay type reaction: %s\n",modRxnStr);
			rxn->type = REACTIONTYPE_OTHER_DECAY;
		}

	}


	rxn->rxnStrLen = (uint8_t)(SDL_strlen(modRxnStr) + 1); //include NULL terminator
	if(rxn->rxnStrLen > MAX_RXN_STRLEN){
		rxn->rxnStrLen = MAX_RXN_STRLEN;
	}
	
	rxn->rxnStrBufStartPos = currentBufPos;
	if((currentBufPos + rxn->rxnStrLen) < ENSDFSTRBUFSIZE){
		SDL_strlcpy(&ensdfStrBuf[currentBufPos],modRxnStr,MAX_RXN_STRLEN);
		ensdfStrBuf[currentBufPos+rxn->rxnStrLen] = '\0'; //terminate string manually
		return rxn->rxnStrLen;
	}else{
		SDL_Log("ERROR: parseRxn - reached end of ENSDF string buffer (should increase its size).\n");
		return 0;
	}
}

void parseLevelE(valWithErr * levelEVal, const nucl *nuclideData, const char * estring, const char * errstring){

	char *tok;
	char *saveptr = NULL;
	char eVal[11];
  eVal[0] = '\0';
  SDL_memcpy(eVal,&estring[0],10);
	eVal[10] = '\0'; //terminate string

	float levelE = -1.0f;

	//get length without trailing spaces
	uint8_t levEStrLen = 10;
	for(int i=9;i>=0;i--){
		if(SDL_isspace(eVal[i])){
			levEStrLen=(uint8_t)i;
		}else{
			break;
		}
	}
	//get the position of the first non-space character
	uint8_t levEStartPos = 10;
	for(uint8_t i=0;i<10;i++){
		if(!(SDL_isspace(eVal[i]))){
			levEStartPos = i;
			break;
		}
	}

	//check for variables in level energy
	if(SDL_isalpha(eVal[levEStrLen-1])&&((levEStrLen==1) || eVal[levEStrLen-2]==' ')){
		//SDL_Log("X eVal: %s\n",eVal);
		
		levelEVal->val=0;
		levelEVal->err=0;
		levelEVal->unit=VALUE_UNIT_NOVAL;
		levelEVal->format = 0; //default
		levelEVal->format |= (uint16_t)(VALUETYPE_X << 5);
		//record variable index (stored value = variable ASCII code)
		levelEVal->format |= (uint16_t)(eVal[levEStrLen-1] << 9);
		
	}else if((levEStartPos < 9)&&(SDL_isalpha(eVal[levEStartPos]))&&(eVal[levEStartPos+2]=='+')){
		//level energy in XX+number format
		//SDL_Log("X+number eVal: %s\n",eVal);

		tok = SDL_strtok_r(eVal,"+",&saveptr);
		if(tok != NULL){
			tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string
			if(tok != NULL){
				levelE = (float)SDL_atof(tok);
				levelEVal->format = 0; //default
				if(SDL_strncmp(estring,"SP",2)==0){
					levelE += nuclideData->sp.val;
				}else if(SDL_strncmp(estring,"SN",2)==0){
					levelE += nuclideData->sn.val;
				}else{
					SDL_Log("WARNING: unknown XX+number level energy: %s\n",estring);
				}
			}else{
				SDL_Log("ERROR: parseLevelE - bad XX+number level energy string: %s\n",estring);
				exit(-1);
			}
		}else{
			SDL_Log("ERROR: parseLevelE - bad XX+number level energy string: %s\n",estring);
			exit(-1);
		}
		SDL_memcpy(eVal,&estring[0],10); //re-constitute original buffer
		eVal[10] = '\0'; //terminate string
	}else if((levEStartPos < 10)&&(SDL_isalpha(eVal[levEStartPos]))&&(eVal[levEStartPos+1]=='+')){
		//level energy in X+number format
		//SDL_Log("X+number eVal: %s\n",eVal);
		tok = SDL_strtok_r(eVal,"+",&saveptr);
		if(tok != NULL){
			tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string
			if(tok != NULL){
				levelE = (float)SDL_atof(tok);
				levelEVal->format = 0; //default
				levelEVal->format |= (uint16_t)(VALUETYPE_PLUSX << 5);
			}else{
				SDL_Log("ERROR: parseLevelE - bad X+number level energy string: %s\n",estring);
				exit(-1);
			}
		}else{
			SDL_Log("ERROR: parseLevelE - bad X+number level energy string: %s\n",estring);
			exit(-1);
		}
		SDL_memcpy(eVal,&estring[0],10); //re-constitute original buffer
		eVal[10] = '\0'; //terminate string
		levelEVal->format |= (uint16_t)(eVal[levEStartPos] << 9);
	}else if((levEStrLen > 1)&&(eVal[levEStrLen-2]=='+')&&(SDL_isalpha(eVal[levEStrLen-1]))){
		//level energy in number+X format
		//SDL_Log("number+X eVal: %s\n",eVal);
		tok = SDL_strtok_r(eVal,"+",&saveptr);
		if(tok != NULL){
			levelE = (float)SDL_atof(tok);
			tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string
			if(tok != NULL){
				levelEVal->format = 0; //default
				levelEVal->format |= (uint16_t)(VALUETYPE_PLUSX << 5);
				levelEVal->format |= (uint16_t)(tok[0] << 9);
				//SDL_Log("variable: %c\n",tok[0]);
			}
		}
		SDL_memcpy(eVal,&estring[0],10); //re-constitute original buffer
		eVal[10] = '\0'; //terminate string
	}else{
		//normal level energy
		//SDL_Log("normal eVal: %s (length %u)\n",eVal,levEStrLen);
		levelE = (float)SDL_atof(eVal);
		levelEVal->format = 0; //default
		//SDL_Log("Found level at %f keV from string: %s\n",(double)levelE,eVal);
	}

	if(levelE >= 0.0f){
		//get the number of sig figs in the level energy
		//SDL_Log("eVal: %s\n",eVal);
		tok = SDL_strtok_r(eVal,".",&saveptr);
		if(tok!=NULL){
			//SDL_Log("%s\n",tok);
			tok = SDL_strtok_r(NULL,"E+",&saveptr); //some level energies are specified with exponents, or relative to a variable (eg. 73.0+X)
			if(tok!=NULL){
				
				//SDL_Log("%s\n",tok);
				uint16_t len = (uint16_t)SDL_strlen(tok);
				//check for trailing empty spaces
				for(uint16_t i=0;i<len;i++){
					if(SDL_isspace(tok[i])){
						len = i;
						break;
					}
				}
				levelEVal->format |= (uint16_t)(len & 15U);
				//SDL_Log("format: %u\n",levelEVal->format);
				if(((levelEVal->format >> 5U) & 15U) != VALUETYPE_PLUSX){
					tok = SDL_strtok_r(NULL,"",&saveptr); //get the remaining part of the string (only get past here if the value was expressed in exponent form)
					if(tok!=NULL){
						//SDL_Log("energy in exponent form: %s\n",eVal);
						//value was in exponent format
						levelEVal->exponent = (int8_t)SDL_atoi(tok);
						levelE = levelE / powf(10.0f,(float)(levelEVal->exponent));
						levelEVal->format |= (uint16_t)(1U << 4); //exponent flag
					}
				}
			}else{
				//potentially an exponent form value with no decimal place
				SDL_memcpy(eVal,&estring[0],10); //re-constitute original buffer
				eVal[10] = '\0'; //terminate string
				tok = SDL_strtok_r(eVal,"E",&saveptr);
				//SDL_Log("eVal: %s\n",eVal);
				if(tok!=NULL){
					tok = SDL_strtok_r(NULL,"",&saveptr); //get the remaining part of the string (only get past here if the value was expressed in exponent form)
					if(tok!=NULL){
						//SDL_Log("%s\n",tok);
						//value was in exponent format
						levelEVal->exponent = (int8_t)SDL_atoi(tok);
						levelE = levelE / powf(10.0f,(float)(levelEVal->exponent));
						levelEVal->format |= (uint16_t)(1U << 4); //exponent flag
					}
				}
			}
		}
		if((levelE==0.0f)&&((levelEVal->format & 15U) == 0)){
			levelEVal->format |= 1U; //always include at least one decimal place for ground states, for aesthetic purposes
		}
		uint8_t levelEerr = (uint8_t)SDL_atoi(errstring);

		//assign level energy values
		levelEVal->val=levelE;
		levelEVal->err=levelEerr;
		levelEVal->unit=VALUE_UNIT_KEV;
		
	}
}


//parse half-life values for a given level
void parseHalfLife(level * lev, const char * hlstring){

	char *tok;
	char *saveptr = NULL;
  char hlAndUnitVal[11]; //both the half-life and its unit
  char hlVal[11], hlUnitVal[4];
  char hlErrVal[7];
  hlVal[0] = '\0';
  hlUnitVal[0] = '\0';
  hlErrVal[0] = '\0';
  SDL_memcpy(hlAndUnitVal,&hlstring[0],10);
  hlAndUnitVal[10] = '\0'; //terminate string
  tok = SDL_strtok_r(hlAndUnitVal, " ",&saveptr);
  if(tok!=NULL){
    //SDL_Log("%s\n",tok);
    SDL_strlcpy(hlVal,tok,11);
    tok = SDL_strtok_r(NULL, "",&saveptr);
    if(tok!=NULL){
      //SDL_Log("%s\n",tok);
      SDL_strlcpy(hlUnitVal,tok,4);
      for(uint8_t i=0;i<3;i++){
        if(SDL_isspace(hlUnitVal[i])){
          hlUnitVal[i] = '\0'; //terminate string at first space
        }
				if(i==2){
					hlUnitVal[3] = '\0'; //terminate string at end
				}
      }
    }
  }
	//convert unit to uppercase
	for(size_t i=0; i<SDL_strlen(hlUnitVal); i++){
		hlUnitVal[i] = (char)SDL_toupper(hlUnitVal[i]);
	}
  SDL_memcpy(hlErrVal,&hlstring[10],6);
  hlErrVal[6] = '\0'; //terminate string

	lev->halfLife.val = -1.0f;
	lev->halfLife.err = (uint8_t)SDL_atoi(hlErrVal);
  lev->halfLife.format = 0;
  lev->halfLife.unit=VALUE_UNIT_NOVAL;

  //SDL_Log("%s\n",hlstring);
  //SDL_Log("hlVal = %s, hlUnitVal = %s, hlErrVal = %s\n",hlVal,hlUnitVal,hlErrVal);

	if(SDL_strcmp(hlVal,"")==0){
    //SDL_Log("Couldn't parse half-life info from string: %s\n",hlstring);
    return;
  }else if(SDL_strcmp(hlVal,"?")==0){
		return; //no measured value
	}else if(SDL_strcmp(hlVal,"STABLE")==0){
		lev->halfLife.val = 1.0E20f;
		lev->halfLife.unit = VALUE_UNIT_STABLE;
	}else{
		lev->halfLife.val = (float)SDL_atof(hlVal);
    tok = SDL_strtok_r(hlVal,".",&saveptr);
    if(tok!=NULL){
      //SDL_Log("%s\n",tok);
      tok = SDL_strtok_r(NULL,"E+",&saveptr);
      if(tok!=NULL){
        //SDL_Log("%s\n",tok);
        lev->halfLife.format = (uint16_t)SDL_strlen(tok);
        if(lev->halfLife.format > 15U){
          lev->halfLife.format = 15U; //only 4 bits available for precision
        }
        tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string (the part after the exponent, if it exists)
        if(tok!=NULL){
          //value was in exponent format
					lev->halfLife.exponent = (int8_t)SDL_atoi(tok);
					//SDL_Log("%s, parsed to %i\n",tok,lev->halfLife.exponent);
					lev->halfLife.val = lev->halfLife.val / powf(10.0f,(float)(lev->halfLife.exponent));
          lev->halfLife.format |= (uint16_t)(1U << 4); //exponent flag
        }
      }else{
        tok = SDL_strtok_r(hlVal,"E",&saveptr);
        if(tok!=NULL){
          tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string (the part after the exponent, if it exists)
          if(tok!=NULL){
            //value was in exponent format
            lev->halfLife.exponent = (int8_t)SDL_atoi(tok);
						//SDL_Log("%s, parsed to %i\n",tok,lev->halfLife.exponent);
						lev->halfLife.val = lev->halfLife.val / powf(10.0f,(float)(lev->halfLife.exponent));
						lev->halfLife.format |= (uint16_t)(1U << 4); //exponent flag
          }
        }
      }

    }

    if(lev->halfLife.val<=0.0f){
      lev->halfLife.unit = VALUE_UNIT_STABLE;
    }else if(SDL_strcmp(hlUnitVal,"Y")==0){
      lev->halfLife.unit = VALUE_UNIT_YEARS;
    }else if(SDL_strcmp(hlUnitVal,"D")==0){
      lev->halfLife.unit = VALUE_UNIT_DAYS;
    }else if(SDL_strcmp(hlUnitVal,"H")==0){
      lev->halfLife.unit = VALUE_UNIT_HOURS;
    }else if((SDL_strcmp(hlUnitVal,"M")==0)||(SDL_strcmp(hlUnitVal,"MIN")==0)){
      lev->halfLife.unit = VALUE_UNIT_MINUTES;
    }else if((SDL_strcmp(hlUnitVal,"S")==0)||(SDL_strcmp(hlUnitVal,"SEC")==0)){
      lev->halfLife.unit = VALUE_UNIT_SECONDS;
    }else if(SDL_strcmp(hlUnitVal,"MS")==0){
      lev->halfLife.unit = VALUE_UNIT_MILLISECONDS;
    }else if(SDL_strcmp(hlUnitVal,"US")==0){
      lev->halfLife.unit = VALUE_UNIT_MICROSECONDS;
    }else if(SDL_strcmp(hlUnitVal,"NS")==0){
      lev->halfLife.unit = VALUE_UNIT_NANOSECONDS;
    }else if(SDL_strcmp(hlUnitVal,"PS")==0){
      lev->halfLife.unit = VALUE_UNIT_PICOSECONDS;
    }else if(SDL_strcmp(hlUnitVal,"FS")==0){
      lev->halfLife.unit = VALUE_UNIT_FEMTOSECONDS;
    }else if(SDL_strcmp(hlUnitVal,"AS")==0){
      lev->halfLife.unit = VALUE_UNIT_ATTOSECONDS;
    }else if(SDL_strcmp(hlUnitVal,"EV")==0){
      lev->halfLife.unit = VALUE_UNIT_EV;
    }else if(SDL_strcmp(hlUnitVal,"KEV")==0){
      lev->halfLife.unit = VALUE_UNIT_KEV;
    }else if(SDL_strcmp(hlUnitVal,"MEV")==0){
      lev->halfLife.unit = VALUE_UNIT_MEV;
    }else{
			//assume keV if no unit given (this occurs once in the Nov 2024 ENSDF data)
			//SDL_Log("Unit: %s\n",hlUnitVal);
      lev->halfLife.unit = VALUE_UNIT_KEV;
    }

    
		if(hlErrVal[0]=='+'){
			//asymmetric errors
			//SDL_Log("err: %s\n",hlErrVal);
			tok = SDL_strtok_r(hlErrVal, "-",&saveptr);
			if(tok != NULL){
				lev->halfLife.err = (uint8_t)SDL_atoi(tok); //positive error
				tok = SDL_strtok_r(NULL, "",&saveptr); //get rest of the string
				if(tok!=NULL){
					uint16_t negErr = ((uint16_t)SDL_atoi(tok) & 127U); //negative error
					//SDL_Log("neg err: %u\n",negErr);
					lev->halfLife.format |= (uint16_t)(VALUETYPE_ASYMERROR << 5);
					lev->halfLife.format |= (uint16_t)(negErr << 9);
				}
			}
		}else{
			//check for special value type
			tok = SDL_strtok_r(hlErrVal, " ",&saveptr);
			if(tok!=NULL){
				if(SDL_strcmp(tok,"GT")==0){
					lev->halfLife.format |= (uint16_t)(VALUETYPE_GREATERTHAN << 5);
				}else if(SDL_strcmp(tok,"GT")==0){
					lev->halfLife.format |= (uint16_t)(VALUETYPE_GREATERTHAN << 5);
				}else if(SDL_strcmp(tok,"GE")==0){
					lev->halfLife.format |= (uint16_t)(VALUETYPE_GREATEROREQUALTHAN << 5);
				}else if(SDL_strcmp(tok,"LT")==0){
					lev->halfLife.format |= (uint16_t)(VALUETYPE_LESSTHAN << 5);
				}else if(SDL_strcmp(tok,"LE")==0){
					lev->halfLife.format |= (uint16_t)(VALUETYPE_LESSOREQUALTHAN << 5);
				}else if(SDL_strcmp(tok,"AP")==0){
					lev->halfLife.format |= (uint16_t)(VALUETYPE_APPROX << 5);
				}else if(SDL_strcmp(tok,"?")==0){
					lev->halfLife.format |= (uint16_t)(VALUETYPE_UNKNOWN << 5);
				}
			}
		}
		
    
	}

}

//parse spin parity values for a given level
//varDat: contains spin variable data which is common to the entire nuclide
void parseSpinPar(ndata *nd, level * lev, sp_var_data * varDat, char * spstring){

	char *tok;
	char *saveptr = NULL;
	char str[256], tmpstr[256], tmpstr2[256], val[MAXNUMPARSERVALS][256];
	int numTok=0;
	uint8_t origLevFormat = lev->format;
	uint16_t lsBrakStart = 0;
	uint16_t lsSqBrakStart = 0;

	lev->numSpinParVals=0;
	lev->firstSpinParVal = nd->numSpinParVals;
	//SDL_Log("--------\nstring: %s\n",spstring);

	//check for invalid strings
	SDL_strlcpy(str,spstring,256);
	tok = SDL_strtok_r(str, " ",&saveptr);
	if(tok == NULL){
		//SDL_Log("energy %f, strings: %s,%s\n",lev->energy,spstring,tok);
		//SDL_Log("Not a valid spin-parity value.\n");
		//getc(stdin);
		return;
	}
	/*SDL_strlcpy(str,spstring,256);
	tok = strtok (str, ".");
	if((tok == NULL)||(SDL_strcmp(tok,spstring)!=0)){
		//SDL_Log("%s\n",tok);
		//SDL_Log("Not a valid spin-parity value.\n");
		//getc(stdin);
		return;
	}*/

	SDL_strlcpy(str,spstring,256);
	tok = strtok (str, " ,");
	SDL_strlcpy(val[numTok],tok,256);
	while(tok != NULL){
		tok = strtok (NULL, " ,");
		if(tok!=NULL){
			numTok++;
			if(numTok<MAXNUMPARSERVALS){
				SDL_strlcpy(val[numTok],tok,256);
			}else{
				numTok--;
				break;
			}
		}
	}
	numTok++;

	/*SDL_Log("string: %s, number of tokens: %i\n",spstring,numTok);
	for(i=0;i<numTok;i++){
		SDL_Log("| %s ",val[i]);
	}
	SDL_Log("\n");*/

	uint8_t tentative = TENTATIVESP_NONE;
	uint8_t flipTentAfter = 0;
	uint8_t flipAssumedAfter = 0;

	if(numTok<=0){
		return;
	}
	if(nd->numSpinParVals>=MAXSPINPARVAL){
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"parseSpinPar - number of spin-parity values exceeds maximum possible (%i)!\n",MAXSPINPARVAL);
		exit(-1);
	}
	if((SDL_strcmp(val[0],"+")==0)&&(numTok==1)){
		nd->spv[nd->numSpinParVals].parVal = 1;
		nd->spv[nd->numSpinParVals].spinVal = 255;
		nd->spv[nd->numSpinParVals].format |= ((TENTATIVESP_NOSPIN & 15U) << 10U);
		lev->numSpinParVals=1;
		nd->numSpinParVals += lev->numSpinParVals;
		return;
	}else if((SDL_strcmp(val[0],"-")==0)&&(numTok==1)){
		nd->spv[nd->numSpinParVals].parVal = -1;
		nd->spv[nd->numSpinParVals].spinVal = 255;
		nd->spv[nd->numSpinParVals].format |= ((TENTATIVESP_NOSPIN & 15U) << 10U);
		lev->numSpinParVals=1;
		nd->numSpinParVals += lev->numSpinParVals;
		return;
	}else{
		for(int i=0;i<numTok;i++){
			if(nd->numSpinParVals>=MAXSPINPARVAL){
				SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"parseSpinPar - number of spin-parity values exceeds maximum possible (%i)!\n",MAXSPINPARVAL);
				exit(-1);
			}

			uint8_t lsBrak = 0; //temp var for bracket checking
			uint8_t rsBrak = 0; //temp var for bracket checking
			uint8_t lsSqBrak = 0; //temp var for bracket checking
			uint8_t rsSqBrak = 0; //temp var for bracket checking
			uint8_t spVarNum = 255; //temp var for spin variable assignment

			//special cases
			if((SDL_strcmp(val[i],"TO")==0)||(SDL_strcmp(val[i],"to")==0)){
				//specifies a range between the prior and next spin values
				//eg. '3/2 TO 7/2', '8+ to 10+' (in 54Co)
				nd->spv[nd->numSpinParVals].format |= ((TENTATIVESP_RANGE & 15U) << 10U);
				nd->spv[nd->numSpinParVals].spinVal = 255;
				lev->numSpinParVals++;
				nd->numSpinParVals++;
				//printf("to %s\n",val[i+1]);
				continue;
			}else if(SDL_strcmp(val[i],"&")==0){
				//equivalent to a comma 
				continue;
			}else if((SDL_strcmp(val[i],"AND")==0)||(SDL_strcmp(val[i],"and")==0)){
				//equivalent to a comma 
				continue;
			}else if((i<(numTok-1))&&(SDL_strcmp(val[i],"HIGH")==0)&&(SDL_strcmp(val[i+1],"J")==0)){
				nd->spv[nd->numSpinParVals].format |= ((TENTATIVESP_HIGHJ & 15U) << 10U);
				nd->spv[nd->numSpinParVals].spinVal = 255;
				lev->numSpinParVals++;
				nd->numSpinParVals++;
				i++;
				continue;
			}else if((i<(numTok-1))&&(SDL_strcmp(val[i],"LOW")==0)&&(SDL_strcmp(val[i+1],"J")==0)){
				nd->spv[nd->numSpinParVals].format |= ((TENTATIVESP_LOWJ & 15U) << 10U);
				nd->spv[nd->numSpinParVals].spinVal = 255;
				lev->numSpinParVals++;
				nd->numSpinParVals++;
				i++;
				continue;
			}

			//check for J+number variable spin case
			uint8_t varSpin=0;
			for(int j=((int)SDL_strlen(val[i])-1); j>=0; j--){
				if(j<((int)SDL_strlen(val[i])-1)){
					if(j>0){
						if(val[i][j]=='+'){
							if(SDL_isdigit(val[i][j+1])){
								varSpin=1;
								break;
							}
						}
					}
				}
				if(SDL_isalpha(val[i][j])){
					varSpin=1;
				}
			}
			if(varSpin){
				//J or J+number variable spin value
				//SDL_Log("Variable spin string: %s\n",spstring);
				lev->format = 0;
				//SDL_Log("val: %s\n",val[i]);
				if(val[i][0] == '('){
					lsBrak = 1;
					lsBrakStart = (uint16_t)lev->numSpinParVals;
				}
				int len = (int)SDL_strlen(val[i]);
				if(val[i][len-1]==')'){
					rsBrak = 1;
				}
				nd->spv[nd->numSpinParVals].format = 1;
				SDL_strlcpy(tmpstr,val[i],256);
				tok = SDL_strtok_r(tmpstr,"(+",&saveptr);
				if(tok!=NULL){
					SDL_strlcpy(tmpstr2,tok,256);
					tok = SDL_strtok_r(NULL,")",&saveptr);
					if(tok!=NULL){
						//SDL_Log("variable name (with offset): %s\n",tmpstr2);
						//check variable name
						for(int16_t j=0;j<(varDat->numSpVars);j++){
							//SDL_Log("%i %s %s\n",j,tmpstr2,varDat->spVars[j]);
							if(SDL_strcmp(tmpstr2,varDat->spVars[j])==0){
								spVarNum = (uint8_t)((uint8_t)(j) & 31U);
								nd->spv[nd->numSpinParVals].format |= (VALUETYPE_NUMBER << 1U);
								nd->spv[nd->numSpinParVals].format |= (uint16_t)(spVarNum << 5U); //set variable index
								//SDL_Log("variable index %u\n",spVarNum);
							}
						}
						if(spVarNum == 255){
							//SDL_Log("new variable found, index %u\n",varDat->numSpVars);
							//couldn't match to a previous spin variable, make a new one
							if(varDat->numSpVars < MAX_SPIN_VARS){
								nd->spv[nd->numSpinParVals].format |= (VALUETYPE_NUMBER << 1U);
								nd->spv[nd->numSpinParVals].format |= (uint16_t)(varDat->numSpVars << 5U); //set variable index
								SDL_strlcpy(varDat->spVars[varDat->numSpVars],tmpstr2,16);
								varDat->numSpVars++;
							}else{
								SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"parseSpinPar - too many spin variables could not parse value %s, need to increase MAX_SPIN_VARS!\n",val[i]);
								exit(-1);
							}
						}
						if(SDL_strncmp(&val[i][1],"(-)",3)==0){
							//special case: variable spin with -ve parity
							//SDL_Log("variable spin with -ve parity\n");
							nd->spv[nd->numSpinParVals].parVal = -1;
							lev->numSpinParVals++;
							nd->numSpinParVals++;
							return;
						}else if(SDL_strncmp(&val[i][1],"(+)",3)==0){
							//special case: variable spin with +ve parity
							//SDL_Log("variable spin with +ve parity\n");
							nd->spv[nd->numSpinParVals].parVal = 1;
							lev->numSpinParVals++;
							nd->numSpinParVals++;
							return;
						}else{
							SDL_strlcpy(val[i],tok,256); //for further parsing, only give spin value after + sign
						}
					}else{
						//non-offset variable spin value
						//SDL_Log("non offset: %s\n",tmpstr2);
						//check for variable value types
						char varValType[3];
						uint8_t varValTypePos = 255;
						for(int j=2;j<=((int)SDL_strlen(tmpstr2));j++){
							SDL_memcpy(varValType, &tmpstr2[j-2], 2);
							tmpstr2[2] = '\0';
							if(SDL_strcmp(varValType,"GT")==0){
								nd->spv[nd->numSpinParVals].format |= (VALUETYPE_GREATERTHAN << 1U);
								varValTypePos = (uint8_t)(j-2);
								break;
							}else if(SDL_strcmp(varValType,"GE")==0){
								nd->spv[nd->numSpinParVals].format |= (VALUETYPE_GREATEROREQUALTHAN << 1U);
								varValTypePos = (uint8_t)(j-2);
								break;
							}else if(SDL_strcmp(varValType,"LT")==0){
								nd->spv[nd->numSpinParVals].format |= (VALUETYPE_LESSTHAN << 1U);
								varValTypePos = (uint8_t)(j-2);
								break;
							}else if(SDL_strcmp(varValType,"LE")==0){
								nd->spv[nd->numSpinParVals].format |= (VALUETYPE_LESSOREQUALTHAN << 1U);
								varValTypePos = (uint8_t)(j-2);
								break;
							}else if(SDL_strcmp(varValType,"AP")==0){
								nd->spv[nd->numSpinParVals].format |= (VALUETYPE_APPROX << 1U);
								varValTypePos = (uint8_t)(j-2);
								break;
							}
						}
						//SDL_Log("varValTypePos: %u\n",varValTypePos);
						if(varValTypePos == 255){
							//just a variable name
							//SDL_Log("variable name (no offset, default value type): %s\n",tmpstr2);
							nd->spv[nd->numSpinParVals].format |= (VALUETYPE_NUMBER << 1U);
							for(int j=0;j<(varDat->numSpVars);j++){
								if(SDL_strcmp(tmpstr2,varDat->spVars[j])==0){
									spVarNum = (uint8_t)j;
									nd->spv[nd->numSpinParVals].format |= (uint16_t)(spVarNum << 5U); //set variable index
									//SDL_Log("variable index %u\n",spVarNum);
								}
							}
							if(spVarNum == 255){
								//SDL_Log("new variable found, index %u\n",varDat->numSpVars);
								//couldn't match to a previous spin variable, make a new one
								if(varDat->numSpVars < MAX_SPIN_VARS){
									nd->spv[nd->numSpinParVals].format |= (uint16_t)(varDat->numSpVars << 5U); //set variable index
									SDL_strlcpy(varDat->spVars[varDat->numSpVars],tmpstr2,16);
									varDat->numSpVars++;
								}else{
									SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"parseSpinPar - too many spin variables could not parse value %s, need to increase MAX_SPIN_VARS!\n",val[i]);
									exit(-1);
								}
							}
						}else if(varValTypePos >= 1){
							//variable name specified before value type
							if(varValTypePos<=16){
								//get substring corresponding to variable name
								char varName[16];
								SDL_memcpy(varName,&tmpstr2,varValTypePos);
								//SDL_Log("variable name (no offset, special value type): %s\n",varName);
								//check variable name
								for(int j=0;j<(varDat->numSpVars);j++){
									if(SDL_strcmp(varName,varDat->spVars[j])==0){
										spVarNum = (uint8_t)j;
										nd->spv[nd->numSpinParVals].format |= (uint16_t)(spVarNum << 5U); //set variable index
									}
								}
								if(spVarNum == 255){
									//SDL_Log("new variable found, index %u\n",varDat->numSpVars);
									//couldn't match to a previous spin variable, make a new one
									if(varDat->numSpVars < MAX_SPIN_VARS){
										nd->spv[nd->numSpinParVals].format |= (uint16_t)(varDat->numSpVars << 5U); //set variable index
										SDL_strlcpy(varDat->spVars[varDat->numSpVars],varName,16);
										varDat->numSpVars++;
									}else{
										SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"parseSpinPar - too many spin variables could not parse value %s, need to increase MAX_SPIN_VARS!\n",val[i]);
										exit(-1);
									}
								}
							}
						}else{
							//just a variable value type followed by a spin value
							//so not a variable spin
							//SDL_Log("non-variable spin string: %s, tmpstr2: %s\n",spstring,tmpstr2);
							nd->spv[nd->numSpinParVals].format = (uint16_t)(nd->spv[nd->numSpinParVals].format & ~(1U)); //remove variable spin flag
							lev->format = origLevFormat; //restore original level format (including whether spins should be half-integer)
							if(SDL_strlen(tmpstr2) == 2){
								//only have the variable value type, the spin value was separated into the next value
								//i++;
							}
							//SDL_Log("val: %s\n",val[i]);
						}
					}
				}
				//SDL_Log("val: %s\n",val[i]);
			}else{
				//not a variable spin value
				nd->spv[nd->numSpinParVals].format |= (VALUETYPE_NUMBER << 1U);
			}

			//check for cases where the spin-parity value is separated by a space
			if(SDL_strcmp(val[i],"(LE")==0){
				nd->spv[nd->numSpinParVals].format |= (VALUETYPE_LESSOREQUALTHAN << 1U);
				lsBrak = 1;
				lsBrakStart = (uint16_t)lev->numSpinParVals;
				continue;
			}else if(SDL_strcmp(val[i],"LE")==0){
				nd->spv[nd->numSpinParVals].format |= (VALUETYPE_LESSOREQUALTHAN << 1U);
				continue;
			}else if(SDL_strcmp(val[i],"(LT")==0){
				nd->spv[nd->numSpinParVals].format |= (VALUETYPE_LESSTHAN << 1U);
				lsBrak = 1;
				lsBrakStart = (uint16_t)lev->numSpinParVals;
				continue;
			}else if(SDL_strcmp(val[i],"LT")==0){
				nd->spv[nd->numSpinParVals].format |= (VALUETYPE_LESSTHAN << 1U);
				continue;
			}else if(SDL_strcmp(val[i],"(GE")==0){
				nd->spv[nd->numSpinParVals].format |= (VALUETYPE_GREATEROREQUALTHAN << 1U);
				lsBrak = 1;
				lsBrakStart = (uint16_t)lev->numSpinParVals;
				continue;
			}else if(SDL_strcmp(val[i],"GE")==0){
				nd->spv[nd->numSpinParVals].format |= (VALUETYPE_GREATEROREQUALTHAN << 1U);
				continue;
			}else if(SDL_strcmp(val[i],"(GT")==0){
				nd->spv[nd->numSpinParVals].format |= (VALUETYPE_GREATERTHAN << 1U);
				lsBrak = 1;
				lsBrakStart = (uint16_t)lev->numSpinParVals;
				continue;
			}else if(SDL_strcmp(val[i],"GT")==0){
				nd->spv[nd->numSpinParVals].format |= (VALUETYPE_GREATERTHAN << 1U);
				continue;
			}else if(SDL_strcmp(val[i],"(AP")==0){
				nd->spv[nd->numSpinParVals].format |= (VALUETYPE_APPROX << 1U);
				lsBrak = 1;
				lsBrakStart = (uint16_t)lev->numSpinParVals;
				continue;
			}else if(SDL_strcmp(val[i],"AP")==0){
				nd->spv[nd->numSpinParVals].format |= (VALUETYPE_APPROX << 1U);
				continue;
			}

			//check for ranges specified without spaces
			if(val[i][0]=='>'){
				nd->spv[nd->numSpinParVals].format |= (VALUETYPE_GREATERTHAN << 1U);
			}else if(val[i][0]=='<'){
				nd->spv[nd->numSpinParVals].format |= (VALUETYPE_LESSTHAN << 1U);
			}

			//check for brackets
			SDL_strlcpy(tmpstr,val[i],256);
			tok=SDL_strtok_r(tmpstr,"(",&saveptr);
			if(tok!=NULL){
				if(SDL_strcmp(tok,val[i])!=0){
					//bracket exists on left side
					lsBrak = 1;
					lsBrakStart = (uint16_t)lev->numSpinParVals;
				}
			}
			SDL_strlcpy(tmpstr,val[i],256);
			tok=SDL_strtok_r(tmpstr,")",&saveptr);
			if(tok!=NULL){
				if(SDL_strcmp(tok,val[i])!=0){
					//bracket exists on right side
					rsBrak = 1;
				}
			}
			if(flipTentAfter){
				//SDL_Log("setting tentative marker...\n");
				//tentative marker
				if(tentative == TENTATIVESP_NONE)
					tentative = TENTATIVESP_SPINANDPARITY;
				else if(tentative == TENTATIVESP_SPINANDPARITY)
					tentative = TENTATIVESP_NONE;
			}
			if(!lsBrak && rsBrak){
				//right bracket only, tentativeness is the same as the previous value
				//but the next value is outside of the brackets
				flipTentAfter = 1;
			}else if(lsBrak && !rsBrak){
				tentative = TENTATIVESP_SPINANDPARITY;
			}else if(lsBrak && rsBrak){
				tentative = TENTATIVESP_SPINANDPARITY;
			}

			//check for square brackets
			SDL_strlcpy(tmpstr,val[i],256);
			tok=SDL_strtok_r(tmpstr,"[",&saveptr);
			if(tok!=NULL){
				if(SDL_strcmp(tok,val[i])!=0){
					//bracket exists on left side
					lsSqBrak = 1;
					lsSqBrakStart = (uint16_t)lev->numSpinParVals;
				}
			}
			SDL_strlcpy(tmpstr,val[i],256);
			tok=SDL_strtok_r(tmpstr,"]",&saveptr);
			if(tok!=NULL){
				if(SDL_strcmp(tok,val[i])!=0){
					//bracket exists on right side
					rsSqBrak = 1;
				}
			}
			if(flipAssumedAfter){
				//SDL_Log("setting tentative marker...\n");
				//tentative marker
				if(tentative == TENTATIVESP_NONE)
					tentative = TENTATIVESP_ASSUMED;
				else if(tentative == TENTATIVESP_ASSUMED)
					tentative = TENTATIVESP_NONE;
			}
			if(!lsSqBrak && rsSqBrak){
				//right bracket only, tentativeness is the same as the previous value
				//but the next value is outside of the brackets
				flipAssumedAfter = 1;
			}else if(lsSqBrak && !rsSqBrak){
				tentative = TENTATIVESP_ASSUMED;
			}else if(lsSqBrak && rsSqBrak){
				tentative = TENTATIVESP_ASSUMED;
			}

			//check for parity
			SDL_strlcpy(tmpstr,val[i],256);
			tok=SDL_strtok_r(tmpstr,"+-",&saveptr);
			if(tok!=NULL){
				if(SDL_strcmp(tok,val[i])!=0){
					//SDL_Log("setting parity marker, tok: %s, val: %s\n",tok,val[i]);
					//contains parity info
					SDL_strlcpy(tmpstr,val[i],256);
					tok=SDL_strtok_r(tmpstr,"/0123456789GELTAP, ",&saveptr);
					if(tok!=NULL){
						if(SDL_strcmp(tok,"(+)")==0){
							nd->spv[nd->numSpinParVals].parVal = 1;
							nd->spv[nd->numSpinParVals].format |= ((TENTATIVESP_PARITYONLY & 15U) << 10U); //only parity is tentative
						}else if(SDL_strcmp(tok,"(-)")==0){
							nd->spv[nd->numSpinParVals].parVal = -1;
							nd->spv[nd->numSpinParVals].format |= ((TENTATIVESP_PARITYONLY & 15U) << 10U); //only parity is tentative
						}else{
							SDL_strlcpy(tmpstr,val[i],256);
							tok=SDL_strtok_r(tmpstr,"/([0123456789GELTAP, ",&saveptr);
							if(tok!=NULL){
								//SDL_Log("tok: %s\n",tok);
								if((SDL_strcmp(tok,"+")==0)||(SDL_strcmp(tok,"+)")==0)||(SDL_strcmp(tok,"+]")==0)){
									nd->spv[nd->numSpinParVals].parVal = 1;
								}else if((SDL_strcmp(tok,"-")==0)||(SDL_strcmp(tok,"-)")==0)||(SDL_strcmp(tok,"-]")==0)){
									nd->spv[nd->numSpinParVals].parVal = -1;
								}else if(SDL_strcmp(tok,")-")==0){
									//all spin values negative parity
									for(uint16_t j=lsBrakStart;j<lev->numSpinParVals;j++){
										nd->spv[lev->firstSpinParVal + j].parVal = -1;
										uint8_t prevTentative = (uint8_t)((uint16_t)(nd->spv[lev->firstSpinParVal + j].format >> 10U) & 7U);
										if(prevTentative != TENTATIVESP_RANGE){
											nd->spv[lev->firstSpinParVal + j].format = (uint16_t)(nd->spv[lev->firstSpinParVal + j].format & ~(7U << 10U)); //unset tentative type for previous spin-parity values
											nd->spv[lev->firstSpinParVal + j].format |= ((TENTATIVESP_SPINONLY & 15U) << 10U); //only spin is tentative
										}
									}
									nd->spv[nd->numSpinParVals].parVal = -1;
									tentative = TENTATIVESP_SPINONLY; //only spin is tentative
								}else if(SDL_strcmp(tok,")+")==0){
									//all spin values positive parity
									//SDL_Log("Setting all spin values to +ve parity.\n");
									for(uint16_t j=lsBrakStart;j<lev->numSpinParVals;j++){
										nd->spv[lev->firstSpinParVal + j].parVal = 1;
										uint8_t prevTentative = (uint8_t)((uint16_t)(nd->spv[lev->firstSpinParVal + j].format >> 10U) & 7U);
										if(prevTentative != TENTATIVESP_RANGE){
											nd->spv[lev->firstSpinParVal + j].format = (uint16_t)(nd->spv[lev->firstSpinParVal + j].format & ~(7U << 10U)); //unset tentative type for previous spin-parity values
											nd->spv[lev->firstSpinParVal + j].format |= ((TENTATIVESP_SPINONLY & 15U) << 10U); //only spin is tentative
										}
									}
									nd->spv[nd->numSpinParVals].parVal = 1;
									tentative = TENTATIVESP_SPINONLY; //only spin is tentative
								}else if(SDL_strcmp(tok,"]-")==0){
									//all spin values negative parity
									for(uint16_t j=lsSqBrakStart;j<lev->numSpinParVals;j++){
										nd->spv[lev->firstSpinParVal + j].parVal = -1;
										uint8_t prevTentative = (uint8_t)((uint16_t)(nd->spv[lev->firstSpinParVal + j].format >> 10U) & 7U);
										if(prevTentative != TENTATIVESP_RANGE){
											nd->spv[lev->firstSpinParVal + j].format = (uint16_t)(nd->spv[lev->firstSpinParVal + j].format & ~(7U << 10U)); //unset tentative type for previous spin-parity values
											nd->spv[lev->firstSpinParVal + j].format |= ((TENTATIVESP_ASSUMEDSPINONLY & 15U) << 10U); //only spin is tentative
										}
									}
									nd->spv[nd->numSpinParVals].parVal = -1;
									tentative = TENTATIVESP_ASSUMEDSPINONLY; //only spin is tentative
								}else if(SDL_strcmp(tok,"]+")==0){
									//all spin values positive parity
									//SDL_Log("Setting all spin values to +ve parity.\n");
									for(uint16_t j=lsSqBrakStart;j<lev->numSpinParVals;j++){
										nd->spv[lev->firstSpinParVal + j].parVal = 1;
										uint8_t prevTentative = (uint8_t)((uint16_t)(nd->spv[lev->firstSpinParVal + j].format >> 10U) & 7U);
										if(prevTentative != TENTATIVESP_RANGE){
											nd->spv[lev->firstSpinParVal + j].format = (uint16_t)(nd->spv[lev->firstSpinParVal + j].format & ~(7U << 10U)); //unset tentative type for previous spin-parity values
											nd->spv[lev->firstSpinParVal + j].format |= ((TENTATIVESP_ASSUMEDSPINONLY & 15U) << 10U); //only spin is tentative
										}
									}
									nd->spv[nd->numSpinParVals].parVal = 1;
									tentative = TENTATIVESP_ASSUMEDSPINONLY; //only spin is tentative
								}
							}
						}
					}
					
				}
			}

			//extract spin
			nd->spv[nd->numSpinParVals].spinVal = 255; //default to unknown spin
			SDL_strlcpy(tmpstr,val[i],256);
			tok=SDL_strtok_r(tmpstr,"()[]+-, GELTAP><",&saveptr);
			if(tok!=NULL){
				SDL_strlcpy(tmpstr2,tok,256);
				tok=SDL_strtok_r(tok,"/",&saveptr);
				if(SDL_strcmp(tok,tmpstr2)!=0){
					//SDL_Log("Detected half-integer spin.\n");
					if(atoi(tok) >= 255){
						SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION,"high spin value: %i/2\n",atoi(tok));
					}
					nd->spv[nd->numSpinParVals].spinVal=(uint8_t)SDL_atoi(tok);
					//SDL_Log("Spin detected: %u/2\n",nd->spv[nd->numSpinParVals].spinVal);
				}else{
					if(atoi(tmpstr2) >= 255){
						SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION,"high spin value: %i\n",atoi(tmpstr2));
					}
					nd->spv[nd->numSpinParVals].spinVal=(uint8_t)SDL_atoi(tmpstr2);
					//SDL_Log("Spin detected: %u\n",nd->spv[nd->numSpinParVals].spinVal);
				}
			}

			nd->spv[nd->numSpinParVals].format |= (uint16_t)((tentative & 15U) << 10U);
			lev->numSpinParVals++;
			nd->numSpinParVals++;

			//SDL_Log("final assigned variable index: %u\n",((nd->spv[nd->numSpinParVals].format >> 5U) & 15U));
			//SDL_Log("%f keV Entry %i: spin %i (half-int %i), parity %i, tentative %i\n",lev->energy,lev->numSpinParVals,nd->spv[nd->numSpinParVals-1].spinVal,nd->spv[nd->numSpinParVals-1].format,nd->spv[nd->numSpinParVals-1].parVal,nd->spv[nd->numSpinParVals-1].tentative);
		}
		//SDL_Log("number of spin vals: %i\n",lev->numSpinParVals);
		
	}

	//getc(stdin);

}


void getNuclNZ(nucl *nuc, const char *nucName){

	int16_t Z,N;
	
	getENSDFNuclStrNZ(&N,&Z,nucName); //here's where the real work is done
	
	nuc->N=N;
	nuc->Z=Z;
	
}

uint8_t getDcyModeFromENSDFSubstr(const char *substr){
	if(SDL_strcmp(substr,"%IT")==0){
		return DECAYMODE_IT;
	}else if(SDL_strcmp(substr,"%B-")==0){
		return DECAYMODE_BETAMINUS;
	}else if(SDL_strcmp(substr,"%B+")==0){
		return DECAYMODE_BETAPLUS;
	}else if(SDL_strcmp(substr,"%EC")==0){
		return DECAYMODE_EC;
	}else if((SDL_strcmp(substr,"%EC+%B+")==0)||(SDL_strcmp(substr,"%EC+B+")==0)){
		return DECAYMODE_ECANDBETAPLUS;
	}else if(SDL_strcmp(substr,"%B-N")==0){
		return DECAYMODE_BETAMINUS_NEUTRON;
	}else if(SDL_strcmp(substr,"%B-2N")==0){
		return DECAYMODE_BETAMINUS_TWONEUTRON;
	}else if(SDL_strcmp(substr,"%B-3N")==0){
		return DECAYMODE_BETAMINUS_THREENEUTRON;
	}else if(SDL_strcmp(substr,"%B-4N")==0){
		return DECAYMODE_BETAMINUS_FOURNEUTRON;
	}else if(SDL_strcmp(substr,"%B-5N")==0){
		return DECAYMODE_BETAMINUS_FIVENEUTRON;
	}else if(SDL_strcmp(substr,"%B-6N")==0){
		return DECAYMODE_BETAMINUS_SIXNEUTRON;
	}else if(SDL_strcmp(substr,"%B-7N")==0){
		return DECAYMODE_BETAMINUS_SEVENNEUTRON;
	}else if(SDL_strcmp(substr,"%B-P")==0){
		return DECAYMODE_BETAMINUS_PROTON;
	}else if(SDL_strcmp(substr,"%B+P")==0){
		return DECAYMODE_BETAPLUS_PROTON;
	}else if(SDL_strcmp(substr,"%B+2P")==0){
		return DECAYMODE_BETAPLUS_TWOPROTON;
	}else if(SDL_strcmp(substr,"%B+3P")==0){
		return DECAYMODE_BETAPLUS_THREEPROTON;
	}else if(SDL_strcmp(substr,"%B+A")==0){
		return DECAYMODE_BETAPLUS_ALPHA;
	}else if(SDL_strcmp(substr,"%ECP")==0){
		return DECAYMODE_EC_PROTON;
	}else if(SDL_strcmp(substr,"%EC2P")==0){
		return DECAYMODE_EC_TWOPROTON;
	}else if(SDL_strcmp(substr,"%EC3P")==0){
		return DECAYMODE_EC_THREEPROTON;
	}else if(SDL_strcmp(substr,"%ECA")==0){
		return DECAYMODE_EC_ALPHA;
	}else if(SDL_strcmp(substr,"%P")==0){
		return DECAYMODE_PROTON;
	}else if(SDL_strcmp(substr,"%2P")==0){
		return DECAYMODE_TWOPROTON;
	}else if(SDL_strcmp(substr,"%N")==0){
		return DECAYMODE_NEUTRON;
	}else if((SDL_strcmp(substr,"%2N")==0)||(SDL_strcmp(substr,"%2n")==0)){
		return DECAYMODE_TWONEUTRON;
	}else if(SDL_strcmp(substr,"%D")==0){
		return DECAYMODE_DEUTERON;
	}else if(SDL_strcmp(substr,"%3H")==0){
		return DECAYMODE_3H;
	}else if(SDL_strcmp(substr,"%3HE")==0){
		return DECAYMODE_3HE;
	}else if(SDL_strcmp(substr,"%A")==0){
		return DECAYMODE_ALPHA;
	}else if(SDL_strcmp(substr,"%B-A")==0){
		return DECAYMODE_BETAMINUS_ALPHA;
	}else if(SDL_strcmp(substr,"%SF")==0){
		return DECAYMODE_SPONTANEOUSFISSION;
	}else if(SDL_strcmp(substr,"%B-SF")==0){
		return DECAYMODE_BETAMINUS_SPONTANEOUSFISSION;
	}else if(SDL_strcmp(substr,"%ECSF")==0){
		return DECAYMODE_EC_SPONTANEOUSFISSION;
	}else if(SDL_strcmp(substr,"%EC+%B+SF")==0){
		return DECAYMODE_ECANDBETAPLUS_SPONTANEOUSFISSION;
	}else if(SDL_strcmp(substr,"%2B-")==0){
		return DECAYMODE_2BETAMINUS;
	}else if(SDL_strcmp(substr,"%2B+")==0){
		return DECAYMODE_2BETAPLUS;
	}else if(SDL_strcmp(substr,"%2EC")==0){
		return DECAYMODE_2EC;
	}else if(SDL_strcmp(substr,"%8BE")==0){
		return DECAYMODE_8BE;
	}else if(SDL_strcmp(substr,"%12C")==0){
		return DECAYMODE_12C;
	}else if(SDL_strcmp(substr,"%14C")==0){
		return DECAYMODE_14C;
	}else if((SDL_strcmp(substr,"%{+20}Ne")==0)||(SDL_strcmp(substr,"%20NE")==0)){
		return DECAYMODE_20NE;
	}else if((SDL_strcmp(substr,"%{+24}Ne")==0)||(SDL_strcmp(substr,"%24NE")==0)){
		return DECAYMODE_24NE;
	}else if((SDL_strcmp(substr,"%{+25}Ne")==0)||(SDL_strcmp(substr,"%25NE")==0)){
		return DECAYMODE_25NE;
	}else if((SDL_strcmp(substr,"%{+28}Mg")==0)||(SDL_strcmp(substr,"%28MG")==0)){
		return DECAYMODE_28MG;
	}else if((SDL_strcmp(substr,"%{+34}Si")==0)||(SDL_strcmp(substr,"%34SI")==0)){
		return DECAYMODE_34SI;
	}else if(SDL_strcmp(substr,"%|b{+-}")==0){
		return DECAYMODE_BETAMINUS;
	}else if(SDL_strcmp(substr,"%|b{+-}n")==0){
		return DECAYMODE_BETAMINUS_NEUTRON;
	}else if(SDL_strcmp(substr,"%|b{+-}2n")==0){
		return DECAYMODE_BETAMINUS_TWONEUTRON;
	}else if(SDL_strcmp(substr,"%|b{+-}3n")==0){
		return DECAYMODE_BETAMINUS_THREENEUTRON;
	}else if(SDL_strcmp(substr,"%|b{++}")==0){
		return DECAYMODE_BETAPLUS;
	}else if(SDL_strcmp(substr,"%|b{++}")==0){
		return DECAYMODE_BETAPLUS;
	}else if(SDL_strcmp(substr,"%|e+%|b{++}")==0){
		return DECAYMODE_ECANDBETAPLUS;
	}else if(SDL_strcmp(substr,"%|e")==0){
		return DECAYMODE_EC;
	}else if(SDL_strcmp(substr,"%|a")==0){
		return DECAYMODE_ALPHA;
	}else{
		/*if((SDL_strcmp(substr,"XREF")!=0)&&(SDL_strcmp(substr,"ISPIN")!=0)&&(SDL_strcmp(substr,"MOMM1")!=0)&&(SDL_strcmp(substr,"MOME2")!=0)&&(SDL_strcmp(substr,"%")!=0)){
			SDL_Log("Unknown decay mode string: %s\n",substr);
		}*/
		return DECAYMODE_ENUM_LENGTH;
	}
}

#define CCS_MAXBUFSIZE 32
void cleanCommentStr(char *comBuff){
	//use find and replace to de-uglify strings
	//SDL_Log("cleaning string: %s\n",comBuff);
	char *modComBuff;
	
	modComBuff = findReplaceAllUTF8("${B[","[",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("]:}","]:",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("{B[","[",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("%|e+%|b","%ε/β",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("|b","β",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("E|g","E(γ)",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("I|g","I(γ)",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("ce|g","CEγ",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("|g","γ",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("|G","Γ",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("|D","Δ",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("|S","Σ",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("|d","δ",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("|p","π",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("|n","ν",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("|e","ε",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("|m","μ",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("|q","θ",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("|a","α",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("|s","σ",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("|*","×",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("|?","≈",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("|h","χ",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("|l","λ",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("|w","ω",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("|t","τ",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("T{-1/2}","t½",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("|^","↑",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("|<","≤",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("|>","≥",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("og|","og",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("s{-","s(",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("p{-","p(",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("d{-","d(",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("f{-","f(",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("g{-","g(",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("h{-","h(",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("i{-","i(",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("}{-","}(",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8(" ce "," CE ",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("$Ce ","$CE ",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8(" Ms "," μs ",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("%EC","%ε",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("%B+$","%β⁺: ",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("%B+","%β⁺",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("%B-","%β⁻",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("%B","%β",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("%A","%α",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8(")~#",")",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("$from"," from",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("CONF ","Configuration: ",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8(" kev "," keV ",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("~"," ",comBuff); //LaTeX-style notation used in 229mTh comments
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);

	//handle superscript/subscript sequences
	char ssBuff[CCS_MAXBUFSIZE];
	char ssReplace[CCS_MAXBUFSIZE*4];
	int len = (int)SDL_strlen(comBuff);
	for(int i=0; i<len;i++){
		if(SDL_strncmp(&comBuff[i],"{+",2)==0){
			for(int j=0; j<(CCS_MAXBUFSIZE-1); j++){
				if(comBuff[i+j] != '}'){
					ssBuff[j] = comBuff[i+j];
				}else{
					ssBuff[j] = '}';
					ssBuff[j+1] = '\0'; //terminate string
					break;
				}
				if(j==(CCS_MAXBUFSIZE-2)){
					SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION,"Invalid superscript sequence in comment: %s\n",comBuff);
					ssBuff[j+1] = '\0'; //terminate string
				}
			}
			char *modssBuff;
			modssBuff = findReplaceAllUTF8("{+","",ssBuff);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("}","",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("0","⁰",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("1","¹",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("2","²",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("3","³",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("4","⁴",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("5","⁵",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("6","⁶",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("7","⁷",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("8","⁸",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("9","⁹",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("-","⁻",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("+","⁺",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("/","ᐟ",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("u","ᵘ",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("m","ᵐ",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("g","ᵍ",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8(",","'",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modComBuff = findReplaceAllUTF8(ssBuff,ssReplace,comBuff);
			SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
			SDL_free(modComBuff);
			i += ((int)SDL_strlen(ssReplace)); //jump forward in string until after the superscript sequence
			len = (int)SDL_strlen(comBuff); //recalculate
		}else if(SDL_strncmp(&comBuff[i],"{-",2)==0){
			for(int j=0; j<(CCS_MAXBUFSIZE-1); j++){
				if(comBuff[i+j] != '}'){
					ssBuff[j] = comBuff[i+j];
				}else{
					ssBuff[j] = '}';
					ssBuff[j+1] = '\0'; //terminate string
					break;
				}
				if(j==(CCS_MAXBUFSIZE-2)){
					SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION,"Invalid subscript sequence in comment: %s\n",comBuff);
					ssBuff[j+1] = '\0'; //terminate string
				}
			}
			char *modssBuff;
			modssBuff = findReplaceAllUTF8("{-","",ssBuff);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("}","",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("0","₀",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("1","₁",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("2","₂",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("3","₃",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("4","₄",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("5","₅",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("6","₆",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("7","₇",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("8","₈",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("9","₉",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("-","₋",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8("+","₊",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modssBuff = findReplaceAllUTF8(",","̓",ssReplace);
			SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
			SDL_free(modssBuff);
			modComBuff = findReplaceAllUTF8(ssBuff,ssReplace,comBuff);
			SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
			SDL_free(modComBuff);
			i += ((int)SDL_strlen(ssReplace)); //jump forward in string until after the subscript sequence
			len = (int)SDL_strlen(comBuff); //recalculate
		}
	}
	
	//handle italic sequences
	//since we don't have italic font glyphs, and these are mostly used for uncertainties,
	//just enclose the values in brackets
	//SDL_Log("comBuff: %s\n",comBuff);
	len = (int)SDL_strlen(comBuff);
	for(int i=0; i<len;i++){
		uint8_t italicIsErr = 1; //flag as to whether the italicized value is an error (generally the case if it's a number)
		if((SDL_strncmp(&comBuff[i],"{I",2)==0)||(SDL_strncmp(&comBuff[i],"{i",2)==0)){
			for(int j=0; j<(CCS_MAXBUFSIZE-1); j++){
				if((j>1)&&(SDL_isalpha(comBuff[i+j]))){
					italicIsErr = 0;
				}
				if(comBuff[i+j] != '}'){
					ssBuff[j] = comBuff[i+j];
				}else if(comBuff[i+j] == '\0'){
					//early end of input string
					ssBuff[j] = '}';
					ssBuff[j+1] = '\0'; //terminate string
					break;
				}else{
					ssBuff[j] = '}';
					ssBuff[j+1] = '\0'; //terminate string
					break;
				}
				if(j==(CCS_MAXBUFSIZE-2)){
					ssBuff[j+1] = '\0'; //terminate string
				}
			}
			char *modssBuff;
			if(italicIsErr){
				modssBuff = findReplaceAllUTF8("{I","(",ssBuff);
				SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
				SDL_free(modssBuff);
				modssBuff = findReplaceAllUTF8("{i","(",ssReplace);
				SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
				SDL_free(modssBuff);
				modssBuff = findReplaceAllUTF8("}",")",ssReplace);
				SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
				SDL_free(modssBuff);
			}else{
				modssBuff = findReplaceAllUTF8("{I","",ssBuff);
				SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
				SDL_free(modssBuff);
				modssBuff = findReplaceAllUTF8("{i","",ssReplace);
				SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
				SDL_free(modssBuff);
				modssBuff = findReplaceAllUTF8("}","",ssReplace);
				SDL_strlcpy(ssReplace,modssBuff,CCS_MAXBUFSIZE*4);
				SDL_free(modssBuff);
			}
			modComBuff = findReplaceAllUTF8(ssBuff,ssReplace,comBuff);
			SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
			SDL_free(modComBuff);
			i += ((int)SDL_strlen(ssReplace)); //jump forward in string until after the superscript sequence
			len = (int)SDL_strlen(comBuff); //recalculate
		}
	}

	//clean up any remaining brackets
	modComBuff = findReplaceAllUTF8("{","(",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);
	modComBuff = findReplaceAllUTF8("}",")",comBuff);
	SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
	SDL_free(modComBuff);

}

//parses a substring containing info on a single decay mode
//eg. '%EC+%B+>99.87'
//returns 1 if successful
uint8_t parseDcyModeSubstr(ndata *nd, const uint16_t dcyModeInd, const char *substr){
	
	char *tok, *tok2;
	char *saveptr = NULL;
	char substrCpy[ENSDF_LINE_SIZE], valBuff[16], errBuff[16];

	//SDL_Log("Parsing decay mode substring: %s\n",substr);
	SDL_strlcpy(substrCpy,substr,ENSDF_LINE_SIZE);
	tok = SDL_strtok_r(substrCpy," =><",&saveptr);
	if(tok!=NULL){
		uint8_t dcyMode = getDcyModeFromENSDFSubstr(tok);
		if(dcyMode != DECAYMODE_ENUM_LENGTH){
			nd->dcyMode[dcyModeInd].type = dcyMode;
			nd->dcyMode[dcyModeInd].prob.unit = VALUETYPE_NUMBER; //default
		}else{
			return 0;
		}
		//check for decay modes using '>' or '<'
		SDL_strlcpy(substrCpy,substr,ENSDF_LINE_SIZE);
		tok = SDL_strtok_r(substrCpy,">",&saveptr);
		tok = SDL_strtok_r(NULL,"$ ,",&saveptr);
		if(tok!=NULL){
			//SDL_Log("Parsing decay mode with '>'.\n");
			nd->dcyMode[dcyModeInd].prob.unit = VALUETYPE_GREATERTHAN;
		}else{
			SDL_strlcpy(substrCpy,substr,ENSDF_LINE_SIZE);
			tok = SDL_strtok_r(substrCpy,"<",&saveptr);
			tok = SDL_strtok_r(NULL,"$ ,",&saveptr);
			if(tok!=NULL){
				//SDL_Log("Parsing decay mode with '<'.\n");
				nd->dcyMode[dcyModeInd].prob.unit = VALUETYPE_LESSTHAN;
			}
		}
		SDL_strlcpy(substrCpy,substr,ENSDF_LINE_SIZE);
		tok = SDL_strtok_r(substrCpy," =><",&saveptr);
		tok = SDL_strtok_r(NULL,"$ ,",&saveptr);
		if(tok!=NULL){
			//SDL_Log("value tok: %s\n",tok);
			SDL_strlcpy(valBuff,tok,15); //value
			tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string
			if(tok!=NULL){
				//SDL_Log("err tok: %s\n",tok);
				SDL_strlcpy(errBuff,tok,15); //error on value
			}
			tok2 = SDL_strtok_r(valBuff," ",&saveptr);
			if(tok2 != NULL){
				//SDL_Log("tok2: %s\n",tok2);
				if(SDL_strcmp(tok2,"GT")==0){
					nd->dcyMode[dcyModeInd].prob.unit = VALUETYPE_GREATERTHAN;
					tok2 = SDL_strtok_r(NULL," ",&saveptr);
				}else if(SDL_strcmp(tok2,"GE")==0){
					nd->dcyMode[dcyModeInd].prob.unit = VALUETYPE_GREATEROREQUALTHAN;
					tok2 = SDL_strtok_r(NULL," ",&saveptr);
				}else if(SDL_strcmp(tok2,"LT")==0){
					nd->dcyMode[dcyModeInd].prob.unit = VALUETYPE_LESSTHAN;
					tok2 = SDL_strtok_r(NULL," ",&saveptr);
				}else if(SDL_strcmp(tok2,"LE")==0){
					nd->dcyMode[dcyModeInd].prob.unit = VALUETYPE_LESSOREQUALTHAN;
					tok2 = SDL_strtok_r(NULL," ",&saveptr);
				}else if(SDL_strcmp(tok2,"AP")==0){
					nd->dcyMode[dcyModeInd].prob.unit = VALUETYPE_APPROX;
					tok2 = SDL_strtok_r(NULL," ",&saveptr);
				}else if(SDL_strcmp(tok2,"?")==0){
					nd->dcyMode[dcyModeInd].prob.unit = VALUETYPE_UNKNOWN;
					tok2 = SDL_strtok_r(NULL," ",&saveptr);
				}
				if(tok2!=NULL){
					nd->dcyMode[dcyModeInd].prob.format = 0;
					char valueCpy[16];
					SDL_strlcpy(valueCpy,tok2,15);
					SDL_strlcpy(valBuff,valueCpy,16);
					//SDL_Log("%s\n",tok2);
					float probVal = (float)SDL_atof(tok2);

					if(probVal >= 0.0f){
						//get the number of sig figs in the decay probability
						//SDL_Log("valBuff: %s\n",valBuff);
						tok2 = SDL_strtok_r(valBuff,".",&saveptr);
						if(tok2!=NULL){
							//SDL_Log("%s\n",tok2);
							tok2 = SDL_strtok_r(NULL,"E+",&saveptr); //some decay probabilites are specified with exponents
							if(tok2!=NULL){
								
									//SDL_Log("%s\n",tok2);
									uint16_t len = (uint16_t)SDL_strlen(tok2);
									//check for trailing empty spaces
									for(uint16_t i=0;i<len;i++){
										if(SDL_isspace(tok2[i])){
											len = i;
											break;
										}
									}
									nd->dcyMode[dcyModeInd].prob.format |= (uint16_t)(len & 15U);
									//SDL_Log("format: %u\n",nd->dcyMode[dcyModeInd].prob.format);
									if(((nd->dcyMode[dcyModeInd].prob.format >> 5U) & 15U) != VALUETYPE_PLUSX){
										tok2 = SDL_strtok_r(NULL,"",&saveptr); //get the remaining part of the string (only get past here if the value was expressed in exponent form)
										if(tok2!=NULL){
											//SDL_Log("decay probability in exponent form: %s\n",valueCpy);
											//value was in exponent format
											nd->dcyMode[dcyModeInd].prob.exponent = (int8_t)SDL_atoi(tok2);
											probVal = probVal / powf(10.0f,(float)(nd->dcyMode[dcyModeInd].prob.exponent));
											nd->dcyMode[dcyModeInd].prob.format |= (uint16_t)(1U << 4); //exponent flag
										}
									}
							}else{
								//potentially an exponent form value with no decimal place
								SDL_strlcpy(valBuff,valueCpy,16);
								tok2 = SDL_strtok_r(valBuff,"E",&saveptr);
								if(tok2!=NULL){
									tok2 = SDL_strtok_r(NULL,"",&saveptr); //get the remaining part of the string (only get past here if the value was expressed in exponent form)
									if(tok2!=NULL){
										//SDL_Log("%s\n",tok2);
										//value was in exponent format
										nd->dcyMode[dcyModeInd].prob.exponent = (int8_t)SDL_atoi(tok2);
										probVal = probVal / powf(10.0f,(float)(nd->dcyMode[dcyModeInd].prob.exponent));
										nd->dcyMode[dcyModeInd].prob.format |= (uint16_t)(1U << 4); //exponent flag
									}
								}
							}
						}
						
					}

					nd->dcyMode[dcyModeInd].prob.val = probVal;
					//SDL_Log("prob val: %f\n",(double)nd->dcyMode[dcyModeInd].prob.val);
					
					//quick consistency check - if the probability is exactly zero,
					//then there's probably something wrong with the parsing
					//(likely an improperly formatted string)
					if((nd->dcyMode[dcyModeInd].prob.val == 0.0f)&&(nd->dcyMode[dcyModeInd].prob.unit == VALUETYPE_NUMBER)){
						return 0;
					}
					
					//handle errors
					if(tok != NULL){ //error string was valid, so errBuff was defined earlier
						if(errBuff[0]=='+'){
							//asymmetric errors
							//SDL_Log("err: %s\n",errBuff);
							tok2 = SDL_strtok_r(errBuff, "-",&saveptr);
							if(tok2 != NULL){
								//SDL_Log("pos err: %s\n",tok2);
								nd->dcyMode[dcyModeInd].prob.err = (uint8_t)SDL_atoi(tok2); //positive error
								tok2 = SDL_strtok_r(NULL, "",&saveptr); //get rest of the string
								if(tok2 != NULL){
									uint16_t negErr = ((uint16_t)SDL_atoi(tok2) & 127U); //negative error
									//SDL_Log("neg err: %u\n",negErr);
									nd->dcyMode[dcyModeInd].prob.format |= (uint16_t)(VALUETYPE_ASYMERROR << 5);
									nd->dcyMode[dcyModeInd].prob.format |= (uint16_t)(negErr << 9);
								}
							}
						}else{
							nd->dcyMode[dcyModeInd].prob.err = (uint8_t)SDL_atoi(errBuff);
							//SDL_Log("err: %u\n",nd->dcyMode[dcyModeInd].prob.err);
						}
					}
				}else if(tok != NULL){
					//error string was valid, so errBuff was defined earlier
					//in this case, we have a string like '%SF LE 12.5',
					//where '12.5' was put into errBuff
					char valueCpy[16];
					SDL_strlcpy(valueCpy,errBuff,16);
					float probVal = (float)SDL_atof(errBuff);
					
					//count sig figs
					tok2 = SDL_strtok_r(errBuff,".",&saveptr);
					if(tok2!=NULL){
						//SDL_Log("%s\n",tok2);
						tok2 = SDL_strtok_r(NULL,"E+",&saveptr); //some decay probabilites are specified with exponents
						if(tok2!=NULL){
							
								//SDL_Log("%s\n",tok2);
								uint16_t len = (uint16_t)SDL_strlen(tok2);
								//check for trailing empty spaces
								for(uint16_t i=0;i<len;i++){
									if(SDL_isspace(tok2[i])){
										len = i;
										break;
									}
								}
								nd->dcyMode[dcyModeInd].prob.format |= (uint16_t)(len & 15U);
								//SDL_Log("format: %u\n",nd->dcyMode[dcyModeInd].prob.format);
								if(((nd->dcyMode[dcyModeInd].prob.format >> 5U) & 15U) != VALUETYPE_PLUSX){
									tok2 = SDL_strtok_r(NULL,"",&saveptr); //get the remaining part of the string (only get past here if the value was expressed in exponent form)
									if(tok2!=NULL){
										//SDL_Log("decay probability in exponent form: %s\n",valueCpy);
										//value was in exponent format
										nd->dcyMode[dcyModeInd].prob.exponent = (int8_t)SDL_atoi(tok2);
										probVal = probVal / powf(10.0f,(float)(nd->dcyMode[dcyModeInd].prob.exponent));
										nd->dcyMode[dcyModeInd].prob.format |= (uint16_t)(1U << 4); //exponent flag
									}
								}
						}else{
							//potentially an exponent form value with no decimal place
							SDL_strlcpy(errBuff,valueCpy,16);
							tok2 = SDL_strtok_r(errBuff,"E",&saveptr);
							if(tok2!=NULL){
								tok2 = SDL_strtok_r(NULL,"",&saveptr); //get the remaining part of the string (only get past here if the value was expressed in exponent form)
								if(tok2!=NULL){
									//SDL_Log("%s\n",tok2);
									//value was in exponent format
									nd->dcyMode[dcyModeInd].prob.exponent = (int8_t)SDL_atoi(tok2);
									probVal = probVal / powf(10.0f,(float)(nd->dcyMode[dcyModeInd].prob.exponent));
									nd->dcyMode[dcyModeInd].prob.format |= (uint16_t)(1U << 4); //exponent flag
								}
							}
						}
					}

					nd->dcyMode[dcyModeInd].prob.val = probVal;
				}
			}
			
			//SDL_Log("Found decay with type %u and probability: %f %u (type %u)\n",nd->dcyMode[dcyModeInd].type,(double)nd->dcyMode[dcyModeInd].prob.val,nd->dcyMode[dcyModeInd].prob.err,nd->dcyMode[dcyModeInd].prob.unit);
			return 1;
		}
	}
	return 0;
}

//set initial databae values prior to importing data
void initialize_database(ndata *nd){
	
	SDL_memset(nd,0,sizeof(ndata));
	
	nd->numNucl = -1;
	nd->numLvls = 0;
	nd->numTran = 0;
	nd->numDecModes = 0;
	nd->numRxns = 0;
	nd->numSpinParVals = 0;
	nd->ensdfStrBufLen = 0;
	for(uint32_t i=0;i<MAXNUMNUCL;i++){
		nd->nuclData[i].numLevels = 0;
		nd->nuclData[i].numRxns = 0;
	}
	for(uint32_t i=0;i<MAXNUMLVLS;i++){
		nd->levels[i].numDecModes = -1; //default if no decay mode info in data
	}
	for(uint32_t i=0; i<MAX_PROTON_NUM; i++){
		nd->minNforZ[i] = MAX_NEUTRON_NUM+1;
	}
	for(uint32_t i=0; i<MAX_NEUTRON_NUM; i++){
		nd->minZforN[i] = MAX_PROTON_NUM+1;
	}
	
}

//checks whether a string is all whitespace and returns 1 if true
int isEmpty(const char *str){
  while(*str != '\0'){
    if(!SDL_isspace((unsigned char)*str)){
			return 0;
		}
    str++;
  }
  return 1;
}

//function to parse ENSDF data files
int parseENSDFFile(const char * filePath, ndata * nd){

  FILE *efile;
  char *tok;
	char *saveptr = NULL;
  char str[256];//string to be read from file (will be tokenized)
  char nuclNameStr[10];
  char line[256],val[MAXNUMPARSERVALS][256];
  int tokPos;//position when tokenizing
  int firstQLine = 1; //flag to specify whether Q values have been read in for a specific nucleus
	uint8_t qValDecModeFlag = 0; //flag specifying whether a Q-value was parsed as a decay mode
	uint8_t decModeLineParsed = 0; //flag specifying whether a decay mode line has already been parsed
	uint8_t qValDecModeType = DECAYMODE_ENUM_LENGTH; //the specific decay mode specified by Q-value
	double longestIsomerHl = 0.0; //longest isomeric state half-life for a given nucleus
	uint8_t isomerMValInNucl = 0;
	uint8_t lvlComLineIsGood = 0;
	uint8_t tranComLineIsGood = 0;
	sp_var_data varDat;
	reaction_mapping rxnMap;
  
  //subsection of the entry for a particular nucleus that the parser is at
  //each nucleus has multiple entries, including adopted gammas, and gammas 
  //associated with a particlular reaction mechanism
  int subSec=0;
  
  //open the file and read all parameters
  if((efile=fopen(filePath,"r"))==NULL){
    //file doesn't exist, and will be omitted from the database
		//SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION,"Cannot open the ENSDF file %s\n",filePath);
		return 0;
	}

	SDL_Log("Parsing file: %s\n",filePath);

  while(!(feof(efile))){ //go until the end of file is reached

		if(fgets(str,256,efile)!=NULL){ //get an entire line

			SDL_strlcpy(line,str,256); //store the entire line
			//SDL_Log("%s\n",line);
			if(isEmpty(str)){
				subSec++; //empty line, increment which subsection we're on
				firstQLine = 1;
				continue;
			}else{
				tok=SDL_strtok_r(str," ",&saveptr);
				tokPos=0;
				SDL_strlcpy(val[tokPos],tok,256);
				while(tok != NULL){
					tok = SDL_strtok_r(NULL, " ",&saveptr);
					if(tok!=NULL){
						tokPos++;
						if(tokPos<MAXNUMPARSERVALS)
							SDL_strlcpy(val[tokPos],tok,256);
						else
							break;
					}
				}
			}
			
			//increment the nucleus if a new nucleus is found
			char hbuff[15];
			SDL_memcpy(hbuff, &line[9], 14);
			hbuff[14] = '\0';
			if(SDL_strcmp(hbuff,"ADOPTED LEVELS")==0){
				//new nuclide

				//first handle any business arising from the previous nuclide
				if(nd->numNucl > 0){
					if(qValDecModeFlag){
						if(nd->levels[nd->nuclData[nd->numNucl].firstLevel].numDecModes == 0){
							nd->levels[nd->nuclData[nd->numNucl].firstLevel].numDecModes = 1;
							nd->levels[nd->nuclData[nd->numNucl].firstLevel].firstDecMode = nd->numDecModes;
							nd->dcyMode[nd->numDecModes].type = qValDecModeType;
							nd->dcyMode[nd->numDecModes].prob.val = 100.0f;
							nd->dcyMode[nd->numDecModes].prob.err = 0;
							nd->dcyMode[nd->numDecModes].prob.format = 0;
							//SDL_Log("Assigned decay mode %u\n",nd->dcyMode[nd->numDecModes].type);
							nd->numDecModes++;
							if(nd->numDecModes > MAXNUMDECAYMODES){
								SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"Maximum number of decay modes (%i) exceeded!\n",MAXNUMDECAYMODES);
								return -1;
							}
						}
					}
					for(uint8_t i=0; i<nd->nuclData[nd->numNucl].numRxns; i++){
						//SDL_Log("Reaction %u, %u levels.\n",i,rxnMap.rxnPopulatedLvls[i]);
						if(rxnMap.rxnPopulatedLvls[i] == 0){
							//reaction with no populated levels
							//delet it
							for(uint8_t j=i; j<(nd->nuclData[nd->numNucl].numRxns-1); j++){
								SDL_memcpy(&nd->rxn[nd->nuclData[nd->numNucl].firstRxn + j],&nd->rxn[nd->nuclData[nd->numNucl].firstRxn + j + 1],sizeof(reaction));
								rxnMap.rxnPopulatedLvls[j] = rxnMap.rxnPopulatedLvls[j+1];
								//swap bits in reaction patterns
								for(uint32_t k=nd->nuclData[nd->numNucl].firstLevel; k<nd->nuclData[nd->numNucl].firstLevel+nd->nuclData[nd->numNucl].numLevels; k++){
									if(nd->levels[k].populatingRxns & ((uint64_t)(1) << (j+1))){
										nd->levels[k].populatingRxns &= ~((uint64_t)(1) << (j+1)); //unset old position
										nd->levels[k].populatingRxns |= ((uint64_t)(1) << j); //set new position
									}
								}
							}
							nd->nuclData[nd->numNucl].numRxns--;
							nd->numRxns--;
							i-=1;
						}
					}
					//re-order reactions
					uint8_t reorderedRxns = 0;
					reaction tmpRxn;
					//first, bring beta/EC decay reactions to the top of the list
					for(uint8_t i=0; i<nd->nuclData[nd->numNucl].numRxns; i++){
						if(nd->rxn[nd->nuclData[nd->numNucl].firstRxn + i].type == REACTIONTYPE_BETADECAY_EC){
							if(i!=reorderedRxns){
								//swap reactions
								SDL_memcpy(&tmpRxn,&nd->rxn[nd->nuclData[nd->numNucl].firstRxn + reorderedRxns],sizeof(reaction));
								SDL_memcpy(&nd->rxn[nd->nuclData[nd->numNucl].firstRxn + reorderedRxns],&nd->rxn[nd->nuclData[nd->numNucl].firstRxn + i],sizeof(reaction));
								SDL_memcpy(&nd->rxn[nd->nuclData[nd->numNucl].firstRxn + i],&tmpRxn,sizeof(reaction));
								//swap bits in reaction patterns
								for(uint32_t j=nd->nuclData[nd->numNucl].firstLevel; j<nd->nuclData[nd->numNucl].firstLevel+nd->nuclData[nd->numNucl].numLevels; j++){
									uint64_t bit1 = (uint64_t)((nd->levels[j].populatingRxns >> i) & (uint64_t)(1));
									uint64_t bit2 = (uint64_t)((nd->levels[j].populatingRxns >> reorderedRxns) & (uint64_t)(1));
									nd->levels[j].populatingRxns &= ~((uint64_t)(1) << i); //unset
									nd->levels[j].populatingRxns &= ~((uint64_t)(1) << reorderedRxns); //unset
									nd->levels[j].populatingRxns |= (bit1 << reorderedRxns);
									nd->levels[j].populatingRxns |= (bit2 << i);
								}
							}
							reorderedRxns++;
						}
					}
					//then other decay types
					for(uint8_t i=reorderedRxns; i<nd->nuclData[nd->numNucl].numRxns; i++){
						if(nd->rxn[nd->nuclData[nd->numNucl].firstRxn + i].type == REACTIONTYPE_OTHER_DECAY){
							if(i!=reorderedRxns){
								SDL_memcpy(&tmpRxn,&nd->rxn[nd->nuclData[nd->numNucl].firstRxn + reorderedRxns],sizeof(reaction));
								SDL_memcpy(&nd->rxn[nd->nuclData[nd->numNucl].firstRxn + reorderedRxns],&nd->rxn[nd->nuclData[nd->numNucl].firstRxn + i],sizeof(reaction));
								SDL_memcpy(&nd->rxn[nd->nuclData[nd->numNucl].firstRxn + i],&tmpRxn,sizeof(reaction));
								//swap bits in reaction patterns
								for(uint32_t j=nd->nuclData[nd->numNucl].firstLevel; j<nd->nuclData[nd->numNucl].firstLevel+nd->nuclData[nd->numNucl].numLevels; j++){
									uint64_t bit1 = (uint64_t)((nd->levels[j].populatingRxns >> i) & (uint64_t)(1));
									uint64_t bit2 = (uint64_t)((nd->levels[j].populatingRxns >> reorderedRxns) & (uint64_t)(1));
									nd->levels[j].populatingRxns &= ~((uint64_t)(1) << i); //unset
									nd->levels[j].populatingRxns &= ~((uint64_t)(1) << reorderedRxns); //unset
									nd->levels[j].populatingRxns |= (bit1 << reorderedRxns);
									nd->levels[j].populatingRxns |= (bit2 << i);
								}
							}
							reorderedRxns++;
						}
					}
					//then Coulex
					for(uint8_t i=reorderedRxns; i<nd->nuclData[nd->numNucl].numRxns; i++){
						if(nd->rxn[nd->nuclData[nd->numNucl].firstRxn + i].type == REACTIONTYPE_COULEX){
							if(i!=reorderedRxns){
								SDL_memcpy(&tmpRxn,&nd->rxn[nd->nuclData[nd->numNucl].firstRxn + reorderedRxns],sizeof(reaction));
								SDL_memcpy(&nd->rxn[nd->nuclData[nd->numNucl].firstRxn + reorderedRxns],&nd->rxn[nd->nuclData[nd->numNucl].firstRxn + i],sizeof(reaction));
								SDL_memcpy(&nd->rxn[nd->nuclData[nd->numNucl].firstRxn + i],&tmpRxn,sizeof(reaction));
								//swap bits in reaction patterns
								for(uint32_t j=nd->nuclData[nd->numNucl].firstLevel; j<nd->nuclData[nd->numNucl].firstLevel+nd->nuclData[nd->numNucl].numLevels; j++){
									uint64_t bit1 = (uint64_t)((nd->levels[j].populatingRxns >> i) & (uint64_t)(1));
									uint64_t bit2 = (uint64_t)((nd->levels[j].populatingRxns >> reorderedRxns) & (uint64_t)(1));
									nd->levels[j].populatingRxns &= ~((uint64_t)(1) << i); //unset
									nd->levels[j].populatingRxns &= ~((uint64_t)(1) << reorderedRxns); //unset
									nd->levels[j].populatingRxns |= (bit1 << reorderedRxns);
									nd->levels[j].populatingRxns |= (bit2 << i);
								}
							}
							reorderedRxns++;
						}
					}
					//make sure any levels populated in the decay of another level flagged as populated in a given reaction
					//are also flagged for that reaction
					for(uint8_t i=reorderedRxns; i<nd->nuclData[nd->numNucl].numRxns; i++){
						for(uint32_t j=(uint32_t)(nd->nuclData[nd->numNucl].firstLevel+nd->nuclData[nd->numNucl].numLevels-1); j>=nd->nuclData[nd->numNucl].firstLevel; j--){
							if(nd->levels[j].populatingRxns & ((uint64_t)(1) << i)){
								for(uint32_t k=nd->levels[j].firstTran; k<nd->levels[j].firstTran+nd->levels[j].numTran; k++){
									uint32_t finalLevelInd = (uint32_t)(j - nd->tran[k].finalLvlOffset);
									nd->levels[finalLevelInd].populatingRxns |= ((uint64_t)(1) << i);
								}
							}
						}
					}
				}
				

				if(nd->numNucl<MAXNUMNUCL){
					nd->numNucl++;
					subSec=0; //we're at the beginning of the entry for this nuclide
					longestIsomerHl = 0.0;
					isomerMValInNucl = 0;
					qValDecModeFlag = 0;
					decModeLineParsed = 0;
					qValDecModeType = DECAYMODE_ENUM_LENGTH;
					nd->nuclData[nd->numNucl].numIsomerMVals = 0;
					nd->nuclData[nd->numNucl].longestIsomerLevel = MAXNUMLVLS;
					nd->nuclData[nd->numNucl].abundance.unit = VALUE_UNIT_NOVAL; //default
					nd->nuclData[nd->numNucl].firstRxn = nd->numRxns;
					SDL_memset(&varDat,0,sizeof(sp_var_data));
					//SDL_Log("Adding gamma data for nucleus %s\n",val[0]);
					SDL_memcpy(nuclNameStr,val[0],10);
					nuclNameStr[9] = '\0'; //terminate string
					getNuclNZ(&nd->nuclData[nd->numNucl],nuclNameStr); //get N and Z
					if((nd->nuclData[nd->numNucl].N > MAX_NEUTRON_NUM)||(nd->nuclData[nd->numNucl].Z > MAX_PROTON_NUM)){
						SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"parseENSDFFile - invalid proton (%i) or neutron (%i) number.\n",nd->nuclData[nd->numNucl].Z,nd->nuclData[nd->numNucl].N);
						return -1;
					}
					//check for unobserved/inferred/tentative nuclei
					char obsbuff[8];
					SDL_memcpy(obsbuff, &line[23], 7);
					obsbuff[7] = '\0';
					if(SDL_strcmp(obsbuff,":NOT OB")==0){
						nd->nuclData[nd->numNucl].flags = OBSFLAG_UNOBSERVED;
					}else if(SDL_strcmp(obsbuff,":UNOBSE")==0){
						nd->nuclData[nd->numNucl].flags = OBSFLAG_UNOBSERVED;
					}else if(SDL_strcmp(obsbuff,":INFERR")==0){
						nd->nuclData[nd->numNucl].flags = OBSFLAG_INFERRED;
					}else if(SDL_strcmp(obsbuff,":TENTAT")==0){
						nd->nuclData[nd->numNucl].flags = OBSFLAG_TENTATIVE;
					}else{
						nd->nuclData[nd->numNucl].flags = OBSFLAG_OBSERVED;
						int16_t nuclZ = nd->nuclData[nd->numNucl].Z;
						int16_t nuclN = nd->nuclData[nd->numNucl].N;
						if((nuclZ >= 0)&&(nuclZ < MAX_PROTON_NUM)){
							if(nuclN > nd->maxNforZ[nuclZ]){
								nd->maxNforZ[nuclZ] = (uint16_t)nuclN;
							}
							if(nuclN < nd->minNforZ[nuclZ]){
								if(nuclN >= 0){
									nd->minNforZ[nuclZ] = (uint16_t)nuclN;
								}
							}
						}
						if((nuclN >= 0)&&(nuclN < MAX_NEUTRON_NUM)){
							if(nuclZ > nd->maxZforN[nuclN]){
								nd->maxZforN[nuclN] = (uint16_t)nuclZ;
							}
							if(nuclZ < nd->minZforN[nuclN]){
								if(nuclZ >= 0){
									nd->minZforN[nuclN] = (uint16_t)nuclZ;
								}
							}
						}
						if(nuclN > nd->maxN){
							nd->maxN = (uint16_t)nuclN;
						}
						if(nuclZ > nd->maxZ){
							nd->maxZ = (uint16_t)nuclZ;
						}
					}
				}
			}
			/*//parse the nucleus name
			char nbuff[7];
			SDL_memcpy(nbuff, &line[0], 6);
			nbuff[6] = '\0';*/

			//parse the line type
			char typebuff[4];
			SDL_memcpy(typebuff, &line[5], 3);
			typebuff[3] = '\0';

			

			//parse
			if(nd->numNucl>=0){ //check that indices are valid
				if(subSec==0){ //adopted levels subsection

					//add reactions
					if(SDL_strcmp(typebuff,"  X")==0){
						if(nd->nuclData[nd->numNucl].numRxns < MAXRXNSPERNUCL){
							rxnMap.rxnChar[nd->nuclData[nd->numNucl].numRxns][0] = line[8];
							rxnMap.numRxnChars[nd->nuclData[nd->numNucl].numRxns] = 1;
							rxnMap.rxnPopulatedLvls[nd->nuclData[nd->numNucl].numRxns] = 0;
							char rxnBuff[31];
							SDL_memcpy(rxnBuff, &line[9], 30);
							for(uint8_t i=29; 1; i--){
								if(!(SDL_isspace(rxnBuff[i]))){
									rxnBuff[i+1] = '\0'; //terminate string at end, without trailing whitespace
									break;
								}
							}
							//SDL_Log("rxnBuff: %s\n",rxnBuff);
							uint8_t rxnStrLen = parseRxn(&nd->rxn[nd->numRxns],rxnBuff,nd->ensdfStrBuf,nd->ensdfStrBufLen);
							if((rxnStrLen>0)&&(rxnStrLen <= MAX_RXN_STRLEN)){
								if(nd->numRxns < MAXNUMREACTIONS){
									//check the just-parsed string against previous strings, if an identical string exists, use that one instead
									uint8_t duplStr = 0;
									for(uint16_t i=0; i<nd->numRxns; i++){
										if(SDL_strcmp(&nd->ensdfStrBuf[nd->rxn[nd->numRxns].rxnStrBufStartPos],&nd->ensdfStrBuf[nd->rxn[i].rxnStrBufStartPos])==0){
											nd->rxn[nd->numRxns].rxnStrBufStartPos = nd->rxn[i].rxnStrBufStartPos;
											nd->rxn[nd->numRxns].rxnStrLen = nd->rxn[i].rxnStrLen;
											duplStr = 1;
											break;
										}
									}
									if(duplStr == 0){
										nd->ensdfStrBufLen += rxnStrLen;
									}
									//also check if the reaction is a duplicate of a previous reaction from the same
									//nuclide, if so, flag it to point to that reaction instead
									uint8_t duplRxn = 0;
									for(uint16_t i=0; i<nd->nuclData[nd->numNucl].numRxns; i++){
										if(SDL_strcmp(&nd->ensdfStrBuf[nd->rxn[nd->numRxns].rxnStrBufStartPos],&nd->ensdfStrBuf[nd->rxn[nd->nuclData[nd->numNucl].firstRxn + i].rxnStrBufStartPos])==0){
											if(rxnMap.numRxnChars[i] < MAXCHARSPERRXN){
												rxnMap.rxnChar[i][rxnMap.numRxnChars[i]] = rxnMap.rxnChar[nd->nuclData[nd->numNucl].numRxns][0];
												rxnMap.numRxnChars[i]++;
												duplRxn = 1;
											}
											break;
										}
									}
									if(duplRxn == 0){
										nd->numRxns++;
										nd->nuclData[nd->numNucl].numRxns++;
									}
								}else{
									SDL_Log("ERROR: number of reactions parsed exceeds the maximum (%i).\n",MAXNUMREACTIONS);
									return -1;
								}
							}else if(rxnStrLen!=255){
								SDL_Log("ERROR: couldn't parse reaction string: %s\n",rxnBuff);
								return -1;
							}
						}/*else{
							SDL_Log("WARNING: number of reactions parsed exceeds the maximum per nuclide (%i).\n",MAXRXNSPERNUCL);
						}*/
					}else if((SDL_strcmp(&typebuff[1]," L")==0)&&(!(SDL_isspace(typebuff[0])))){
						if(nd->numLvls > 0){
							char hdbuff[6];
							SDL_memcpy(hdbuff, &line[9], 5);
							hdbuff[5] = '\0';
							if(SDL_strcmp(hdbuff,"XREF=")==0){
								//reaction list for the last parsed level
								//SDL_Log("Found reaction list for level %u.\n",nd->numLvls);
								char rxnListBuf[ENSDF_LINE_SIZE];
								SDL_memcpy(rxnListBuf, &line[14], ENSDF_LINE_SIZE-1);
								for(uint8_t i=126; 1; i--){
									if(!(SDL_isspace(rxnListBuf[i]))){
										rxnListBuf[i+1] = '\0'; //terminate string at end, without trailing whitespace
										break;
									}
								}
								//SDL_Log("rxnListBuf: %s\n",rxnListBuf);
								//check for early end of reaction list ('$' character)
								for(uint8_t i=0; i<((uint8_t)SDL_strlen(rxnListBuf)); i++){
									if(rxnListBuf[i] == '$'){
										rxnListBuf[i] = '\0'; //terminate string
										break;
									}
								}
								if(rxnListBuf[0]=='+'){
									//level appears in all reactions/datasets
									for(uint8_t j=0; j<nd->nuclData[nd->numNucl].numRxns; j++){
										if(j<MAXRXNSPERNUCL){
											nd->levels[nd->numLvls-1].populatingRxns |= ((uint64_t)(1) << j);
											rxnMap.rxnPopulatedLvls[j]++;
										}
									}
								}else if((rxnListBuf[0]=='-')&&(rxnListBuf[1]=='(')){
									//level appears in all reactions/datasets except the ones specified in parantheses
									for(uint8_t j=0; j<nd->nuclData[nd->numNucl].numRxns; j++){
										if(j<MAXRXNSPERNUCL){
											nd->levels[nd->numLvls-1].populatingRxns |= ((uint64_t)(1) << j);
											rxnMap.rxnPopulatedLvls[j]++;
										}
									}
									for(uint8_t i=2; i<((uint8_t)SDL_strlen(rxnListBuf)); i++){
										char lvlRxnChar = rxnListBuf[i];
										if(lvlRxnChar == ')'){
											break;
										}
										for(uint8_t j=0; j<nd->nuclData[nd->numNucl].numRxns; j++){
											if(j<MAXRXNSPERNUCL){
												for(uint8_t k=0; k<rxnMap.numRxnChars[j]; k++){
													if(rxnMap.rxnChar[j][k] == lvlRxnChar){
														nd->levels[nd->numLvls-1].populatingRxns &= ~((uint64_t)(1) << j); //unset reaction
														rxnMap.rxnPopulatedLvls[j]--;
														break;
													}
												}
											}
										}
									}
								}else{
									//standard reaction parsing
									uint8_t skipChar = 0;
									for(uint8_t i=0; i<((uint8_t)SDL_strlen(rxnListBuf)); i++){
										char lvlRxnChar = rxnListBuf[i];
										//skip sections in parantheses
										if(lvlRxnChar == '('){
											skipChar = 1;
										}else if(lvlRxnChar == ')'){
											skipChar = 0;
										}
										if(skipChar == 0){
											for(uint8_t j=0; j<nd->nuclData[nd->numNucl].numRxns; j++){
												if(j<MAXRXNSPERNUCL){
													for(uint8_t k=0; k<rxnMap.numRxnChars[j]; k++){
														if(rxnMap.rxnChar[j][k] == lvlRxnChar){
															//SDL_Log("found rxn for char: %c\n",lvlRxnChar); getc(stdin);
															nd->levels[nd->numLvls-1].populatingRxns |= ((uint64_t)(1) << j);
															rxnMap.rxnPopulatedLvls[j]++;
															break;
														}
													}
												}
											}
										}
									}
								}
							}
						}
					}

					//add levels
					if(nd->numLvls<MAXNUMLVLS){
						if(SDL_strcmp(typebuff,"  L")==0){

							//parse the energy
							char ebuff[11];
							SDL_memcpy(ebuff, &line[9], 10);
							ebuff[10] = '\0';

							//parse the energy error
							char eeBuff[3];
							SDL_memcpy(eeBuff, &line[19], 2);
							eeBuff[2] = '\0';

							//check for ambiguity
							uint8_t ambiguous = 0;
							if(line[79] == '?'){
								ambiguous = 1;
							}

							//parse the level energy
							parseLevelE(&nd->levels[nd->numLvls].energy,&nd->nuclData[nd->numNucl],ebuff,eeBuff);
							if(ambiguous){
								nd->levels[nd->numLvls].energy.unit |= (uint8_t)(1U << 7);
							}
							nd->nuclData[nd->numNucl].numLevels++;
							nd->numLvls++;
							if(nd->nuclData[nd->numNucl].numLevels == 1){
								nd->nuclData[nd->numNucl].firstLevel = nd->numLvls-1;
							}

							//parse and handle level properties not related to energy
							nd->levels[nd->numLvls-1].populatingRxns = 0;
							nd->levels[nd->numLvls-1].hasComment = 0;
							nd->levels[nd->numLvls-1].commentStrBufStartPos = MAX_UINT32_VAL;

							uint8_t halfInt = 0;
							if(((nd->nuclData[nd->numNucl].N + nd->nuclData[nd->numNucl].Z) % 2) != 0){
								halfInt = 1; //odd mass nucleus, half-integer spins
							}

							nd->levels[nd->numLvls-1].format |= halfInt;
							nd->levels[nd->numLvls-1].numDecModes = 0;
							nd->levels[nd->numLvls-1].firstDecMode = nd->numDecModes;
							//parse the level spin and parity
							char spbuff[16];
							SDL_memcpy(spbuff, &line[21], 15);
							spbuff[15] = '\0';
							//SDL_Log("%s\n",spbuff);
							parseSpinPar(nd,&nd->levels[nd->numLvls-1],&varDat,spbuff);
							//parse the half-life information
							char hlBuff[18];
							SDL_memcpy(hlBuff, &line[39], 17);
							hlBuff[17] = '\0';
							//SDL_Log("%s\n",hlBuff);
							parseHalfLife(&nd->levels[nd->numLvls-1],hlBuff);
							//check isomerism
							uint8_t eValueType = (uint8_t)((nd->levels[nd->numLvls-1].energy.format >> 5U) & 15U);
							double en = getLevelEnergykeV(nd,nd->numLvls-1);
							if((en > 0.0)||((nd->nuclData[nd->numNucl].numLevels > 1) && ((eValueType == VALUETYPE_X)||(eValueType == VALUETYPE_PLUSX)))){
								uint8_t hlValueType = (uint8_t)((nd->levels[nd->numLvls-1].halfLife.format >> 5U) & 15U);
								if(!((hlValueType == VALUETYPE_LESSTHAN)||(hlValueType == VALUETYPE_LESSOREQUALTHAN))){
									double hl = getLevelHalfLifeSeconds(nd,nd->numLvls-1);
									if(hl >= 10.0E-9){
										//SDL_Log("E: %f, hl: %f\n",en,hl);
										if(hl >= ISOMER_MVAL_HL_THRESHOLD){
											isomerMValInNucl++; //m-values are somewhat informal but are generally only assigned for longer-lived isomers
											nd->nuclData[nd->numNucl].numIsomerMVals++;
											if(isomerMValInNucl < 8){
												//flag level with its isomer m-value
												nd->levels[nd->numLvls-1].format |= (uint8_t)(isomerMValInNucl << 5U);
											}
										}
										if(hl > longestIsomerHl){
											//SDL_Log("Longest lived isomer found with m-val %u\n",isomerMValInNucl);
											longestIsomerHl = hl;
											nd->nuclData[nd->numNucl].longestIsomerLevel = nd->numLvls-1;
											nd->nuclData[nd->numNucl].longestIsomerMVal = isomerMValInNucl;
											
										}
									}else if((en < ISOMER_MVAL_E_THRESHOLD)&&(eValueType != VALUETYPE_PLUSX)&&(eValueType != VALUETYPE_X)){
										//low energy levels are generally isomers (even if their half-life is unknown)
										//229Th is a famous case
										//only include these if no other long-lived isomers are found
										isomerMValInNucl++;
										nd->nuclData[nd->numNucl].numIsomerMVals++;
										if(isomerMValInNucl < 8){
											//flag level with its isomer m-value
											nd->levels[nd->numLvls-1].format |= (uint8_t)(isomerMValInNucl << 5U);
										}
										if(!(longestIsomerHl > 0.0)&&(hl <= longestIsomerHl)){
											longestIsomerHl = hl;
											nd->nuclData[nd->numNucl].longestIsomerLevel = nd->numLvls-1;
											nd->nuclData[nd->numNucl].longestIsomerMVal = isomerMValInNucl;
										}
									}
								}
							}

							//check whether the level is 'special'
							if((nd->nuclData[nd->numNucl].Z == 6)&&(nd->nuclData[nd->numNucl].N == 6)){
								//12C
								if((en > 7650.0)&&(en < 7660.0)){
									//Hoyle state
									//SDL_Log("Found Hoyle state.\n");
									nd->levels[nd->numLvls-1].format |= (uint8_t)(SPECIALLEVEL_HOYLE << 1U);
								}
							}else if((nd->nuclData[nd->numNucl].Z == 73)&&(nd->nuclData[nd->numNucl].N == 107)){
								//180Ta
								if((en > 77.0)&&(en < 78.0)){
									//Naturally occuring isomer in 180Ta
									nd->levels[nd->numLvls-1].format |= (uint8_t)(SPECIALLEVEL_NATURALLYOCCURINGISOMER << 1U);
								}
							}else if((nd->nuclData[nd->numNucl].Z == 90)&&(nd->nuclData[nd->numNucl].N == 139)){
								//229Th
								if((en > 0.000005)&&(en < 1.0)){
									//Nuclear clock isomer in 229Th
									nd->levels[nd->numLvls-1].format |= (uint8_t)(SPECIALLEVEL_CLOCKISOMER << 1U);
								}
							}else if((nd->nuclData[nd->numNucl].Z == 43)&&(nd->nuclData[nd->numNucl].N == 56)){
								//99Tc
								if((en > 142.6)&&(en < 142.8)){
									//99mTc, SPECT medical isotope
									nd->levels[nd->numLvls-1].format |= (uint8_t)(SPECIALLEVEL_SPECTMEDICAL << 1U);
								}
							}else if((nd->nuclData[nd->numNucl].Z == 26)&&(nd->nuclData[nd->numNucl].N == 27)){
								//53Fe
								if((en > 3040.0)&&(en < 3040.9)){
									//53mFe, E6 decaying isomer
									nd->levels[nd->numLvls-1].format |= (uint8_t)(SPECIALLEVEL_E6ISOMER << 1U);
								}
							}else if((nd->nuclData[nd->numNucl].Z == 27)&&(nd->nuclData[nd->numNucl].N == 26)){
								//53Co
								if((en > 3196.0)&&(en < 3198.0)){
									//53mCo, proton decaying isomer
									nd->levels[nd->numLvls-1].format |= (uint8_t)(SPECIALLEVEL_PDECAYISOMER << 1U);
								}
							}
							
							
						}
					}

					//add decay modes
					uint8_t currentLineIsDcyMode = 0;
					if(nd->nuclData[nd->numNucl].numLevels>0){ //check that indices are valid
						//can parse multiple 'L' lines, but only one 'cL' (comment) line
						//logic here is that if there are many known decay modes, they will be
						//listed across several 'L' lines, but if decay modes are tentative, 
						//they are usually listed per-measurement in 'cL' lines (so they can 
						//repeat if there are multiple measurements), with the best values
						//being at the top
						if((SDL_strcmp(typebuff+1," L")==0)||((SDL_strcmp(typebuff+1,"cL")==0)&&(decModeLineParsed == 0))){
							//parse decay mode info
							//search for first decay string
							//SDL_Log("%s\n",line);
							uint8_t decStrStart = 9;
							for(uint8_t i=9;i<70;i++){
								if(line[i]=='%'){
									decStrStart = i;
									break;
								}
							}
							//SDL_Log("decStrStart: %u\n",decStrStart);
							if(line[decStrStart]=='%'){
								//line contains decay mode info
								//SDL_Log("dec mode found: %s\n",line);
								char dmBuffOrig[ENSDF_LINE_SIZE], dmBuff[ENSDF_LINE_SIZE];
								SDL_memcpy(dmBuffOrig, &line[decStrStart], ENSDF_LINE_SIZE-1-decStrStart);
								dmBuffOrig[ENSDF_LINE_SIZE-1-decStrStart] = '\0';
								//SDL_Log("Original decay mode buffer: %s\n",dmBuffOrig);
								tok = SDL_strtok_r(dmBuffOrig,"$,;",&saveptr);
								while(tok!=NULL){
									//SDL_Log("tok: %s\n",tok);
									SDL_strlcpy(dmBuff,tok,ENSDF_LINE_SIZE);
									if(nd->numDecModes >= MAXNUMDECAYMODES){
										SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"Maximum number of decay modes (%i) exceeded!\n",MAXNUMDECAYMODES);
										return -1;
									}
									if(parseDcyModeSubstr(nd,nd->numDecModes,dmBuff)==1){
										decModeLineParsed = 1;
										currentLineIsDcyMode = 1; //so as not to confuse this with a comment later...
										nd->levels[nd->numLvls-1].numDecModes++;
										nd->numDecModes++;

										//reconstitute buffer
										SDL_memcpy(dmBuffOrig, &line[decStrStart], ENSDF_LINE_SIZE-1-decStrStart);
										dmBuffOrig[ENSDF_LINE_SIZE-1-decStrStart] = '\0';
										//SDL_Log("Decay mode buffer after: %s\n",dmBuffOrig);
										tok = SDL_strtok_r(dmBuffOrig,"$,;",&saveptr);
										if(tok!=NULL){
											for(uint8_t i=0;i<nd->levels[nd->numLvls-1].numDecModes;i++){
												if(tok!=NULL){
													tok = SDL_strtok_r(NULL,"$,;",&saveptr);
												}else{
													break;
												}
											}
										}
										//SDL_Log("tok after: %s\n",tok);

										//check if latest parsed decay mode is equal to any others, discard if so
										for(int8_t levDecMode=2;levDecMode<=(nd->levels[nd->numLvls-1].numDecModes);levDecMode++){
											if(nd->dcyMode[nd->numDecModes-1].type == nd->dcyMode[nd->numDecModes-levDecMode].type){
												if(nd->dcyMode[nd->numDecModes-1].prob.val == nd->dcyMode[nd->numDecModes-levDecMode].prob.val){
													if(nd->dcyMode[nd->numDecModes-1].prob.err == nd->dcyMode[nd->numDecModes-levDecMode].prob.err){
														if(nd->dcyMode[nd->numDecModes-1].prob.exponent == nd->dcyMode[nd->numDecModes-levDecMode].prob.exponent){
															if(nd->dcyMode[nd->numDecModes-1].prob.unit == nd->dcyMode[nd->numDecModes-levDecMode].prob.unit){
																if(nd->dcyMode[nd->numDecModes-1].prob.format == nd->dcyMode[nd->numDecModes-levDecMode].prob.format){
																	//GET 'EM OUTTA HERE
																	nd->levels[nd->numLvls-1].numDecModes--;
																	nd->numDecModes--;
																}
															}
														}
													}
												}
											}
										}

										if((tok==NULL)||(isEmpty(tok))){
											break; //no need to process empty substring at end
										}
									}else{
										break;
									}
								}
								//getc(stdin);
							}
						}
					}

					//SDL_Log("line: %s\n",line);
					if(SDL_strcmp(typebuff+1,"cQ")==0){
						//some GS decays are only specified as Q-values
						//before any of the other level info
						//if there are no other decay modes specified,
						//but a Q-value is present, assume 100% branching
						//to that decay mode
						if(nd->nuclData[nd->numNucl].numLevels == 0){
							//SDL_Log("line: %s\n",line);
							char dmBuff[ENSDF_LINE_SIZE];
							SDL_memcpy(dmBuff, &line[9], ENSDF_LINE_SIZE-10);
							dmBuff[ENSDF_LINE_SIZE-10] = '\0';
							//SDL_Log("dmBuff: %s\n",dmBuff);
							tok = SDL_strtok_r(dmBuff," =",&saveptr);
							if(tok!=NULL){
								//SDL_Log("tok: %s\n",tok);
								if(SDL_strcmp(tok,"$Q(2|b{+-})")==0){
									tok = SDL_strtok_r(NULL," ;",&saveptr);
									if(tok!=NULL){
										if(atof(tok) > 0.0){
											//positive Q-value
											qValDecModeFlag = 1;
											qValDecModeType = DECAYMODE_2BETAMINUS;
										}
									}
								}else if(SDL_strcmp(tok,"$Q(2|b{++})")==0){
									tok = SDL_strtok_r(NULL," ;",&saveptr);
									if(tok!=NULL){
										if(atof(tok) > 0.0){
											//positive Q-value
											qValDecModeFlag = 1;
											qValDecModeType = DECAYMODE_2BETAPLUS;
										}
									}
								}
							}
						}
					}

					if(currentLineIsDcyMode == 0){
						if(nd->nuclData[nd->numNucl].numLevels>0){ //check that indices are valid
							if(SDL_strcmp(typebuff+1,"cL")==0){
								//comment on the current level
								//SDL_Log("line: %s\n",line);
								

								//find the beginning of the comment (remove leading spaces)
								int32_t len = (int32_t)SDL_strlen(line) - 9;
								int32_t comBufStart = 0;
								for(int32_t i=0; i<len; i++){
									if(SDL_isspace(line[9+i])){
										comBufStart++;
									}else{
										break;
									}
								}

								char *comBuff=(char*)SDL_calloc(1,ENSDF_LINE_SIZE);
								char *tmpComBuff=(char*)SDL_calloc(1,ENSDF_LINE_SIZE);
								SDL_memcpy(comBuff, &line[9+comBufStart], ENSDF_LINE_SIZE-10);
								comBuff[ENSDF_LINE_SIZE-10] = '\0';
								len = (int32_t)SDL_strlen(comBuff); //length of the comment

								//remove all repeat spaces from the comment (some are formatted very weirdly)
								for(int32_t i=(len-1); i>=0; i--){
									if((SDL_isspace(comBuff[i]))&&(SDL_isspace(comBuff[i+1]))){
										//shift all characters back by one
										for(int32_t j=i; j<(len-1); j++){
											comBuff[j] = comBuff[j+1];
										}
										len--; //correct the comment length
									}else if((i > 0)&&((comBuff[i-1] == '$')&&(SDL_isspace(comBuff[i])))){
										//Cannot have spaces after $ (comment type identifier)
										//shift all characters back by one
										for(int32_t j=i; j<(len-1); j++){
											comBuff[j] = comBuff[j+1];
										}
										len--; //correct the comment length
									}
								}
								comBuff[len] = '\0';
								
								//pre-process to clean up formatting
								if(len > 0){
									char *modComBuff;
									modComBuff = findReplaceAllUTF8("CONF$","J$",comBuff);
									SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
									SDL_free(modComBuff);
									len = (int32_t)SDL_strlen(comBuff); //new length of the comment
								}

								//SDL_Log("comBuff: %s, len: %u\n",comBuff,len);
								if(len >= 1){

									//figure out the comment type
									//(and only allow one comment of each type)
									if((len >=3)&&((SDL_strncmp(comBuff,"E$",2)==0)||(SDL_strncmp(comBuff,"E ",2)==0))){
										if(!(nd->levels[nd->numLvls-1].hasComment & (uint8_t)(1U << LCOMMENT_ELEVEL))){
											nd->levels[nd->numLvls-1].hasComment |= (uint8_t)(1U << LCOMMENT_ELEVEL);
											lvlComLineIsGood = 2; //new comment
											comBuff[1] = '$'; comBuff[2] = (char)SDL_toupper(comBuff[2]); //enforce standard formatting
										}else{
											lvlComLineIsGood = 0;
										}
									}else if((len >=5)&&(SDL_strncmp(comBuff,"J,T$",4)==0)){
										if(!(nd->levels[nd->numLvls-1].hasComment & (uint8_t)(1U << LCOMMENT_JPI))){
											nd->levels[nd->numLvls-1].hasComment |= (uint8_t)(1U << LCOMMENT_JPI);
											lvlComLineIsGood = 2; //new comment
											comBuff[3] = '$'; comBuff[4] = (char)SDL_toupper(comBuff[4]); //enforce standard formatting
										}else{
											lvlComLineIsGood = 0;
										}
									}else if((len >=3)&&((SDL_strncmp(comBuff,"J$",2)==0)||(SDL_strncmp(comBuff,"J ",2)==0))){
										if(!(nd->levels[nd->numLvls-1].hasComment & (uint8_t)(1U << LCOMMENT_JPI))){
											nd->levels[nd->numLvls-1].hasComment |= (uint8_t)(1U << LCOMMENT_JPI);
											lvlComLineIsGood = 2; //new comment
											comBuff[1] = '$'; comBuff[2] = (char)SDL_toupper(comBuff[2]); //enforce standard formatting
										}else{
											lvlComLineIsGood = 0;
										}
									}else if((len >=3)&&((SDL_strncmp(comBuff,"T$",2)==0)||(SDL_strncmp(comBuff,"T ",2)==0))){
										if(!(nd->levels[nd->numLvls-1].hasComment & (uint8_t)(1U << LCOMMENT_HALFLIFE))){
											nd->levels[nd->numLvls-1].hasComment |= (uint8_t)(1U << LCOMMENT_HALFLIFE);
											lvlComLineIsGood = 2; //new comment
											comBuff[1] = '$'; comBuff[2] = (char)SDL_toupper(comBuff[2]); //enforce standard formatting
										}else{
											lvlComLineIsGood = 0;
										}
									}else if((len >=7)&&((SDL_strncmp(comBuff,"WIDTH$",6)==0)||(SDL_strncmp(comBuff,"WIDTH ",6)==0))){
										if(!(nd->levels[nd->numLvls-1].hasComment & (uint8_t)(1U << LCOMMENT_HALFLIFE))){
											nd->levels[nd->numLvls-1].hasComment |= (uint8_t)(1U << LCOMMENT_HALFLIFE);
											lvlComLineIsGood = 2; //new comment
											comBuff[5] = '$'; comBuff[6] = (char)SDL_toupper(comBuff[6]); //enforce standard formatting
										}else{
											lvlComLineIsGood = 0;
										}
									}else if(SDL_strncmp(comBuff,"${B[",4)==0){
										//expression such as ${B[direct ce detection]:}
										//intended to be a bold header in the comment
										if(lvlComLineIsGood != 0){
											lvlComLineIsGood = 1; //continue previous comment
										}
									}else if(SDL_strncmp(comBuff,"$",1)==0){
										lvlComLineIsGood = 0;
									}else if(SDL_strncmp(comBuff,"MOM",3)==0){
										//moment (unsupported for now)
										lvlComLineIsGood = 0;
									}else if(SDL_strncmp(comBuff,"BE2$",4)==0){
										//B(E2) (unsupported for now)
										lvlComLineIsGood = 0;
									}else if( (SDL_strncmp(comBuff,"%IT:",4)==0)
									|| (SDL_strncmp(comBuff,"%|b{+-}:",8)==0)
									|| (SDL_strncmp(comBuff,"%|b{++}:",8)==0)
									|| (SDL_strncmp(comBuff,"%|e:",4)==0)
									|| (SDL_strncmp(comBuff,"%IT, %|e+%|b{++}:",17)==0)
								  || (SDL_strncmp(comBuff,"%|e+%|b{++}:",12)==0) 
									|| (SDL_strncmp(comBuff,"%EC+%B+$",8)==0) ){
										//decay mode 
										if(!(nd->levels[nd->numLvls-1].hasComment & (uint8_t)(1U << LCOMMENT_DECAYMODE))){
											nd->levels[nd->numLvls-1].hasComment |= (uint8_t)(1U << LCOMMENT_DECAYMODE);
											lvlComLineIsGood = 2; //new comment
											SDL_strlcpy(tmpComBuff,comBuff,ENSDF_LINE_SIZE);
											SDL_snprintf(comBuff,ENSDF_LINE_SIZE,"D$%s",tmpComBuff);
											comBuff[strcspn(comBuff,"\r\n")] = 0; //strips newline characters from the string
											//SDL_Log("decay mode comment: %s",comBuff);
										}else{
											lvlComLineIsGood = 0;
										}
									}else if(SDL_strncmp(comBuff,"|m:",3)==0){
										//mu (unsupported for now)
										lvlComLineIsGood = 0;
									}

									if(lvlComLineIsGood > 0){

										//remove trailing spaces from comment
										for(int32_t i=(int32_t)(len-1); i>0; i--){
											if(SDL_isspace(comBuff[i])){
												comBuff[i] = '\0';
												len = i;
											}else{
												break;
											}
										}

										//SDL_Log("comBuff2: %s, len: %u, lvlComLineIsGood: %u\n",comBuff,len,lvlComLineIsGood);

										cleanCommentStr(comBuff); //use proper unicode symbols
										len = (int32_t)SDL_strlen(comBuff); //figure out length of the comment after modification

										//SDL_Log("comBuff3: %s, len: %u, lvlComLineIsGood: %u\n",comBuff,len,lvlComLineIsGood);
										
										//SDL_Log("%u %u\n",nd->ensdfStrBufLen,len);
										if((nd->ensdfStrBufLen + (uint32_t)(len + 1)) <= ENSDFSTRBUFSIZE){
											if(lvlComLineIsGood == 2){
												//new comment, make sure that the previous comment ends with a period
												if(nd->ensdfStrBufLen >= 2){
													if(nd->ensdfStrBuf[nd->ensdfStrBufLen-1] == '\0'){
														if(nd->ensdfStrBuf[nd->ensdfStrBufLen-2] == ','){
															nd->ensdfStrBuf[nd->ensdfStrBufLen-2] = '.'; //fix comments that end with a comma (eg. 116Ag (6-) isomer spin-parity)
														}else if(nd->ensdfStrBuf[nd->ensdfStrBufLen-2] != '.'){
															nd->ensdfStrBuf[nd->ensdfStrBufLen-1] = '.';
															nd->ensdfStrBuf[nd->ensdfStrBufLen] = '\0';
															nd->ensdfStrBufLen++;
														}
													}else{
														SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION,"unusual ENSDF comment end: %c\n",nd->ensdfStrBuf[nd->ensdfStrBufLen-1]);
													}
												}
											}
											//copy comment to buffer
											SDL_strlcpy(&nd->ensdfStrBuf[nd->ensdfStrBufLen],comBuff,(size_t)(len+1));
											if(nd->levels[nd->numLvls-1].commentStrBufStartPos == MAX_UINT32_VAL){
												//this level doesn't have any comments yet
												nd->levels[nd->numLvls-1].commentStrBufStartPos = nd->ensdfStrBufLen;
											}else if(lvlComLineIsGood == 1){
												//level comment is being continued from the previous line,
												//(this is also not the first line of the comment, otherwise lvlComLineIsGood == 2)
												//remove the null terminator (replace with space)
												nd->ensdfStrBuf[nd->ensdfStrBufLen-1] = ' ';
											}
											nd->ensdfStrBufLen += (uint32_t)(len+1);
										}else{
											SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"cannot parse level comment, buffer size is too small (%u)!\n",ENSDFSTRBUFSIZE);
											exit(-1);	
										}

										if(lvlComLineIsGood == 2){
											lvlComLineIsGood = 1; //first line of the new comment is finished
										}

									}
								}

								SDL_free(comBuff);
								SDL_free(tmpComBuff);

							}else{
								lvlComLineIsGood = 0; //possible non-comment line in-between two comments
							}
						}
					}else{
						lvlComLineIsGood = 0; //possible decay mode in-between two comments
					}

					//add gamma rays
					uint8_t currentLineIsGamProp = 0;
					if(nd->nuclData[nd->numNucl].numLevels>0){ //check that indices are valid
						if(SDL_strcmp(typebuff,"  G")==0){
							//SDL_Log("%s\n",line);
							if(nd->levels[nd->numLvls-1].numTran == 0){
								nd->levels[nd->numLvls-1].firstTran = nd->numTran;
							}
							
							//parse the gamma intensity
							char iBuff[9];
							SDL_memcpy(iBuff, &line[21], 8);
							iBuff[8] = '\0';
							//parse the gamma intensity error
							char ieBuff[3];
							SDL_memcpy(ieBuff, &line[29], 2);
							ieBuff[2] = '\0';
							//parse the gamma multipolarity
							char mBuff[11];
							SDL_memcpy(mBuff, &line[31], 10);
							mBuff[10] = '\0';
							//parse the internal conversion coefficient
							char iccBuff[8];
							SDL_memcpy(iccBuff, &line[55], 7);
							iccBuff[7] = '\0';
							//parse the internal conversion coefficient error
							char icceBuff[3];
							SDL_memcpy(icceBuff, &line[62], 2);
							icceBuff[2] = '\0';
							//parse the mixing ratio
							char deltaBuff[9];
							SDL_memcpy(deltaBuff, &line[41], 8);
							deltaBuff[8] = '\0';
							//parse the internal mixing ratio error
							char deltaeBuff[7];
							SDL_memcpy(deltaeBuff, &line[49], 6);
							deltaeBuff[6] = '\0';
							//parse the energy
							char ebuff[11];
							SDL_memcpy(ebuff, &line[9], 10);
							ebuff[10] = '\0';
							//parse the energy error
							char eeBuff[3];
							SDL_memcpy(eeBuff, &line[19], 2);
							eeBuff[2] = '\0';
							
							uint8_t tentativeE = 0;
							uint8_t ambiguous = 0;
							if(line[79]=='S'){
								tentativeE = 1;
							}else if(line[79]=='?'){
								ambiguous = 1;
							}
							
							uint32_t tranInd = nd->levels[nd->numLvls-1].firstTran + (uint32_t)(nd->levels[nd->numLvls-1].numTran);

							nd->tran[tranInd].hasComment = 0;
							nd->tran[tranInd].commentStrBufStartPos = MAX_UINT32_VAL;

							//process gamma energy
							
							//get length without trailing spaces
							uint8_t gamEStrLen = 10;
							for(int i=9;i>=0;i--){
								if(SDL_isspace(ebuff[i])){
									gamEStrLen=(uint8_t)i;
								}else{
									break;
								}
							}
							//get the position of the first non-space character
							uint8_t gamEStartPos = 10;
							for(uint8_t i=0;i<10;i++){
								if(!(SDL_isspace(ebuff[i]))){
									gamEStartPos = i;
									break;
								}
							}
							
							//check for variables in gamma energy
							float gammaE = 0.0f;
							nd->tran[tranInd].energy.err=0;
							if(SDL_isalpha(ebuff[gamEStrLen-1])&&((gamEStrLen==1) || ebuff[gamEStrLen-2]==' ')){
								//SDL_Log("X ebuff: %s\n",ebuff);
								nd->tran[tranInd].energy.val=0;
								nd->tran[tranInd].energy.unit=VALUE_UNIT_NOVAL;
								nd->tran[tranInd].energy.format = 0; //default
								nd->tran[tranInd].energy.format |= (uint16_t)(VALUETYPE_X << 5U);
								//record variable index (stored value = variable ASCII code)
								nd->tran[tranInd].energy.format |= (uint16_t)(ebuff[gamEStrLen-1] << 9U);
							}else if((gamEStartPos < 10)&&(SDL_isalpha(ebuff[gamEStartPos]))&&(ebuff[gamEStartPos+1]=='+')){
								//gamma energy in X+number format
								//SDL_Log("X+number ebuff: %s\n",ebuff);
								tok = SDL_strtok_r(ebuff,"+",&saveptr);
								if(tok != NULL){
									tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string
									if(tok != NULL){
										gammaE = (float)SDL_atof(tok);
										nd->tran[tranInd].energy.format = 0; //default
										nd->tran[tranInd].energy.format |= (uint16_t)(VALUETYPE_PLUSX << 5U);
									}
								}
								SDL_memcpy(ebuff, &line[9], 10); //re-constitute original buffer
								ebuff[10] = '\0';
								nd->tran[tranInd].energy.format |= (uint16_t)(ebuff[gamEStartPos] << 9U);
							}else if((gamEStrLen > 1)&&(ebuff[gamEStrLen-2]=='+')&&(SDL_isalpha(ebuff[gamEStrLen-1]))){
								//gamma energy in number+X format
								//SDL_Log("number+X ebuff: %s\n",ebuff);
								tok = SDL_strtok_r(ebuff,"+",&saveptr);
								if(tok != NULL){
									gammaE = (float)SDL_atof(tok);
									tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string
									if(tok != NULL){
										nd->tran[tranInd].energy.format = 0; //default
										nd->tran[tranInd].energy.format |= (uint16_t)(VALUETYPE_PLUSX << 5U);
										nd->tran[tranInd].energy.format |= (uint16_t)(tok[0] << 9U);
										//SDL_Log("variable: %c\n",tok[0]);
									}
								}
								SDL_memcpy(ebuff, &line[9], 10); //re-constitute original buffer
								ebuff[10] = '\0';
							}else{
								//normal gamma energy
								//SDL_Log("normal ebuff: %s (length %u)\n",ebuff,gamEStrLen);
								gammaE = (float)SDL_atof(ebuff);
								nd->tran[tranInd].energy.format = 0; //default
								nd->tran[tranInd].energy.format |= (uint16_t)(tentativeE << 9U); //tentative bit
								//SDL_Log("Found gamma at %f keV from string: %s\n",(double)gammaE,ebuff);
							}

							
							//get the number of sig figs
							//SDL_Log("ebuff: %s\n",ebuff);
							tok = SDL_strtok_r(ebuff,".",&saveptr);
							if(tok!=NULL){
								//SDL_Log("tok1: %s\n",tok);
								tok = SDL_strtok_r(NULL,"E",&saveptr); //some gamma energies are specified with exponents
								if(tok!=NULL){
									//SDL_Log("tok2: %s\n",tok);
									uint16_t len = (uint16_t)SDL_strlen(tok);
									//check for trailing empty spaces
									for(uint16_t i=0;i<len;i++){
										if(SDL_isspace(tok[i])){
											len = i;
											break;
										}
									}
									nd->tran[tranInd].energy.format |= (uint16_t)(len & 15U);
									//SDL_Log("format: %u\n",nd->tran[tranInd].energy.format);
									if(((nd->tran[tranInd].energy.format >> 5U) & 15U) != VALUETYPE_PLUSX){
										tok = SDL_strtok_r(NULL,"",&saveptr); //get the remaining part of the string (only get past here if the value was expressed in exponent form)
										if(tok!=NULL){
											//SDL_Log("energy in exponent form: %s\n",ebuff);
											//value was in exponent format
											nd->tran[tranInd].energy.exponent = (int8_t)SDL_atoi(tok);
											gammaE = gammaE / powf(10.0f,(float)(nd->tran[tranInd].energy.exponent));
											nd->tran[tranInd].energy.format |= (uint16_t)(1U << 4U); //exponent flag
										}
									}
								}else{
									//potentially an exponent form value with no decimal place
									SDL_memcpy(ebuff, &line[9], 10); //re-copy buffer
									ebuff[10] = '\0';
									//SDL_Log("ebuff (no decimal): %s\n",ebuff);
									tok = SDL_strtok_r(ebuff,"E",&saveptr);
									if(tok!=NULL){
										//SDL_Log("tok1: %s\n",tok);
										tok = SDL_strtok_r(NULL,"",&saveptr); //get the remaining part of the string (only get past here if the value was expressed in exponent form)
										if(tok!=NULL){
											//SDL_Log("tok2: %s\n",tok);
											//value was in exponent format
											nd->tran[tranInd].energy.exponent = (int8_t)SDL_atoi(tok);
											if(nd->tran[tranInd].energy.exponent < -5){
												//SDL_Log("energy in exponent form: %s\n",ebuff);
											}
											gammaE = gammaE / powf(10.0f,(float)(nd->tran[tranInd].energy.exponent));
											nd->tran[tranInd].energy.format |= (uint16_t)(1U << 4U); //exponent flag
										}
									}
								}
							}
							
							nd->tran[tranInd].energy.val=gammaE;
							if(SDL_strcmp(eeBuff,"GT")==0){
								nd->tran[tranInd].energy.format |= (uint16_t)(VALUETYPE_GREATERTHAN << 5U);
							}else if(SDL_strcmp(eeBuff,"GT")==0){
								nd->tran[tranInd].energy.format |= (uint16_t)(VALUETYPE_GREATERTHAN << 5U);
							}else if(SDL_strcmp(eeBuff,"GE")==0){
								nd->tran[tranInd].energy.format |= (uint16_t)(VALUETYPE_GREATEROREQUALTHAN << 5U);
							}else if(SDL_strcmp(eeBuff,"LT")==0){
								nd->tran[tranInd].energy.format |= (uint16_t)(VALUETYPE_LESSTHAN << 5U);
							}else if(SDL_strcmp(eeBuff,"LE")==0){
								nd->tran[tranInd].energy.format |= (uint16_t)(VALUETYPE_LESSOREQUALTHAN << 5U);
							}else if(SDL_strcmp(eeBuff,"AP")==0){
								nd->tran[tranInd].energy.format |= (uint16_t)(VALUETYPE_APPROX << 5U);
							}else if(SDL_strcmp(eeBuff,"?")==0){
								nd->tran[tranInd].energy.format |= (uint16_t)(VALUETYPE_UNKNOWN << 5U);
							}else{
								nd->tran[tranInd].energy.err=(uint8_t)SDL_atoi(eeBuff);
							}
							if(nd->tran[tranInd].energy.unit != VALUE_UNIT_NOVAL){
								nd->tran[tranInd].energy.unit=VALUE_UNIT_KEV;
							}

							if(ambiguous){
								nd->tran[tranInd].energy.unit |= (uint8_t)(1U << 7);
							}

							//check for final level of transition
							double minEDiff = 1000.0;
							nd->tran[tranInd].finalLvlOffset = 0;
							uint8_t lvlValType = ((nd->levels[nd->numLvls-1].energy.format >> 5U) & 15U);
							uint8_t gammaValType = ((nd->tran[tranInd].energy.format >> 5U) & 15U);
							//SDL_Log("lvl type: %u, gamma type: %u\n",lvlValType,gammaValType);
							//SDL_Log("Lvl E: %f, gamma E: %f\n",getRawValFromDB(&nd->levels[nd->numLvls-1].energy),getRawValFromDB(&nd->tran[tranInd].energy));
							if(nd->numLvls >= 2){
								for(uint32_t lvlInd = (nd->numLvls-2); lvlInd >= nd->nuclData[nd->numNucl].firstLevel; lvlInd--){
									
									//SDL_Log("Level index: %u\n",lvlInd);
									//SDL_Log("Final lvl E: %f\n",getRawValFromDB(&nd->levels[lvlInd].energy));

									if((gammaValType == VALUETYPE_X)&&(lvlValType == VALUETYPE_PLUSX)){
										//handle special case where gamma energy is variable and defines a level
										//offset from a previous level
										double eDiff = fabs(getRawValFromDB(&nd->levels[lvlInd].energy) - getRawValFromDB(&nd->levels[nd->numLvls-1].energy));
										if(eDiff < minEDiff){
											minEDiff = eDiff;
											nd->tran[tranInd].finalLvlOffset = (uint16_t)((nd->numLvls-1) - lvlInd);
										}
										//SDL_Log("finalLvlOffset 1: %u\n",nd->tran[tranInd].finalLvlOffset);
										if(lvlInd == 0){
											break; //handle rare integer overflow case
										}
										continue; //don't evaluate other conditions that don't correspond to this special case
									}
									
									//handle variable level energies (ie. number+X, Y+number...)
									//transitions cannot link between levels defined by different variables
									uint8_t prevLvlValType = ((nd->levels[lvlInd].energy.format >> 5U) & 15U);
									if((lvlValType == VALUETYPE_X)||(lvlValType == VALUETYPE_PLUSX)){
										//SDL_Log("Level %u has variable type %u.\n",nd->numLvls-1,lvlValType);
										if((prevLvlValType != VALUETYPE_X)&&(prevLvlValType != VALUETYPE_PLUSX)){
											if(lvlInd == 0){
												break; //handle rare integer overflow case
											}
											//SDL_Log("  Skipping comparison to level %u as it is not variable.\n",lvlInd);
											continue; //skip
										}else{
											//check that the variables are the same
											uint8_t var = (uint8_t)((nd->levels[nd->numLvls-1].energy.format >> 9U) & 127U);
											uint8_t prevVar = (uint8_t)((nd->levels[lvlInd].energy.format >> 9U) & 127U);
											if(var != prevVar){
												if(lvlInd == 0){
													break; //handle rare integer overflow case
												}
												//SDL_Log("  Skipping comparison to level %u as it doesn not have the same variable (%u, expecting %u).\n",lvlInd,prevVar,var);
												continue; //variables don't match, skip
											}
										}
										//SDL_Log("  Comparing to level %u, energies: %f, %f.\n",lvlInd,getRawValFromDB(&nd->levels[nd->numLvls-1].energy),getRawValFromDB(&nd->levels[lvlInd].energy));
									}else{
										if((prevLvlValType == VALUETYPE_X)||(prevLvlValType == VALUETYPE_PLUSX)){
											if(lvlInd == 0){
												break; //handle rare integer overflow case
											}
											continue; //skip
										}
									}
									
								
									double fudgeFactor = 3.0*SDL_sqrt(pow(getRawErrFromDB(&nd->tran[tranInd].energy),2.0) + pow(getRawErrFromDB(&nd->levels[lvlInd].energy),2.0) + pow(getRawErrFromDB(&nd->levels[nd->numLvls-1].energy),2.0));
									fudgeFactor += pow(getRawValFromDB(&nd->tran[tranInd].energy),2.0)/(2.0E6*(nd->nuclData[nd->numNucl].Z + nd->nuclData[nd->numNucl].N)); //nuclear recoil energy approximation
									if((fudgeFactor < 0.01)||((fudgeFactor < 2.0)&&(getRawErrFromDB(&nd->tran[tranInd].energy) <= 0.000001))){
										fudgeFactor = 2.0; //default assumed energy resolution, when no error is reported 
									}
									//SDL_Log("Fudge factor: %f\n",fudgeFactor);
									double eDiff = fabs(getRawValFromDB(&nd->levels[lvlInd].energy) - (getRawValFromDB(&nd->levels[nd->numLvls-1].energy) - getRawValFromDB(&nd->tran[tranInd].energy)));
									if(eDiff <= fudgeFactor){
										if(eDiff < minEDiff){
											minEDiff = eDiff;
											nd->tran[tranInd].finalLvlOffset = (uint16_t)((nd->numLvls-1) - lvlInd);
										}
										//SDL_Log("finalLvlOffset 2: %u\n",nd->tran[tranInd].finalLvlOffset);
									}
									
									if(lvlInd == 0){
										break; //handle rare integer overflow case
									}
								}

								//if a final level wasn't found with the usual method, 
								//try to simply look for a final level within a few keV
								//without taking the error bars into account	
								if(nd->tran[tranInd].finalLvlOffset == 0){
									//no final level was found yet
									if((lvlValType == VALUETYPE_NUMBER)&&(gammaValType == VALUETYPE_NUMBER)){
										minEDiff = 5.0;
										for(uint32_t lvlInd = (nd->numLvls-2); lvlInd >= nd->nuclData[nd->numNucl].firstLevel; lvlInd--){
											double eDiff = fabs(getRawValFromDB(&nd->levels[lvlInd].energy) - (getRawValFromDB(&nd->levels[nd->numLvls-1].energy) - getRawValFromDB(&nd->tran[tranInd].energy)));
											if(eDiff < minEDiff){
												minEDiff = eDiff;
												nd->tran[tranInd].finalLvlOffset = (uint16_t)((nd->numLvls-1) - lvlInd);
											}
											//SDL_Log("finalLvlOffset 3: %u\n",nd->tran[tranInd].finalLvlOffset);
											if(lvlInd == 0){
												break; //handle rare integer overflow case
											}
										}
									}
								}
							}
							
							//gamma intensity
							float gammaI = (float)SDL_atof(iBuff);
							//get the number of sig figs
							nd->tran[tranInd].intensity.format = 0; //default
							//SDL_Log("ebuff: %s\n",ebuff);
							tok = SDL_strtok_r(iBuff,".",&saveptr);
							if(tok!=NULL){
								//SDL_Log("%s\n",tok);
								tok = SDL_strtok_r(NULL,"E",&saveptr); //some gamma energies are specified with exponents
								if(tok!=NULL){
									//SDL_Log("%s\n",tok);
									nd->tran[tranInd].intensity.format = (uint16_t)SDL_strlen(tok);
									//check for trailing empty spaces
									for(uint16_t i=0;i<nd->tran[tranInd].intensity.format;i++){
										if(SDL_isspace(tok[i])){
											nd->tran[tranInd].intensity.format = i;
											break;
										}
									}
									if(nd->tran[tranInd].intensity.format > 15U){
										nd->tran[tranInd].intensity.format = 15U; //only 4 bits available for precision
									}
									//SDL_Log("format: %u\n",nd->tran[tranInd].intensity.format);
									tok = SDL_strtok_r(NULL,"",&saveptr); //get the remaining part of the string (only get past here if the value was expressed in exponent form)
									if(tok!=NULL){
										//SDL_Log("energy in exponent form: %s\n",ebuff);
										//value was in exponent format
										nd->tran[tranInd].intensity.exponent = (int8_t)SDL_atoi(tok);
										gammaI = gammaI / powf(10.0f,(float)(nd->tran[tranInd].intensity.exponent));
										nd->tran[tranInd].intensity.format |= (uint16_t)(1U << 4); //exponent flag
									}
								}
							}
							
							//gamma intensity: check for special value type
							nd->tran[tranInd].intensity.err=0;
							tok = SDL_strtok_r(ieBuff, " ",&saveptr);
							if(tok!=NULL){
								if(SDL_strcmp(tok,"GT")==0){
									nd->tran[tranInd].intensity.format |= (uint16_t)(VALUETYPE_GREATERTHAN << 5);
								}else if(SDL_strcmp(tok,"GT")==0){
									nd->tran[tranInd].intensity.format |= (uint16_t)(VALUETYPE_GREATERTHAN << 5);
								}else if(SDL_strcmp(tok,"GE")==0){
									nd->tran[tranInd].intensity.format |= (uint16_t)(VALUETYPE_GREATEROREQUALTHAN << 5);
								}else if(SDL_strcmp(tok,"LT")==0){
									nd->tran[tranInd].intensity.format |= (uint16_t)(VALUETYPE_LESSTHAN << 5);
								}else if(SDL_strcmp(tok,"LE")==0){
									nd->tran[tranInd].intensity.format |= (uint16_t)(VALUETYPE_LESSOREQUALTHAN << 5);
								}else if(SDL_strcmp(tok,"AP")==0){
									nd->tran[tranInd].intensity.format |= (uint16_t)(VALUETYPE_APPROX << 5);
								}else if(SDL_strcmp(tok,"?")==0){
									nd->tran[tranInd].intensity.format |= (uint16_t)(VALUETYPE_UNKNOWN << 5);
								}else{
									nd->tran[tranInd].intensity.err=(uint8_t)SDL_atoi(ieBuff);
								}
							}
							
							//gamma conversion coeff
							float gammaICC = (float)SDL_atof(iccBuff);
							//get the number of sig figs
							nd->tran[tranInd].icc.format = 0; //default
							//SDL_Log("iccBuff: %s\n",iccBuff);
							//check for presence of exponent
							uint8_t hasExp = 0;
							for(size_t i=0; i<SDL_strlen(iccBuff);i++){
								if(iccBuff[i]=='E'){
									hasExp = 1;
									break;
								}
							}
							tok = SDL_strtok_r(iccBuff,".",&saveptr);
							if(tok!=NULL){
								//SDL_Log("tok_1: %s\n",tok);
								tok = SDL_strtok_r(NULL,"E",&saveptr); //some values are specified with exponents
								if(tok!=NULL){
									//SDL_Log("tok_2: %s\n",tok);
									nd->tran[tranInd].icc.format = (uint16_t)SDL_strlen(tok);
									//check for trailing empty spaces
									for(uint16_t i=0;i<nd->tran[tranInd].icc.format;i++){
										if(SDL_isspace(tok[i])){
											nd->tran[tranInd].icc.format = i;
											break;
										}
									}
									//SDL_Log("format: %u\n",nd->tran[tranInd].icc.format);
									tok = SDL_strtok_r(NULL,"",&saveptr); //get the remaining part of the string (only get past here if the value was expressed in exponent form)
									if(tok!=NULL){
										//value was in exponent format
										nd->tran[tranInd].icc.exponent = (int8_t)SDL_atoi(tok);
										gammaICC = gammaICC / powf(10.0f,(float)(nd->tran[tranInd].icc.exponent));
										if(nd->tran[tranInd].icc.format > 15U){
											nd->tran[tranInd].icc.format = 15U; //only 4 bits available for precision
										}
										nd->tran[tranInd].icc.format |= (uint16_t)(1U << 4); //exponent flag
										//SDL_Log("ICC in exponent form: %s, exponent: %i\n",line,nd->tran[tranInd].icc.exponent);
									}else if(hasExp){
										//we missed parsing the exponent...
										//assume value was something like '3.E9', in which case the exponent was
										//earlier parsed as the format instead
										SDL_memcpy(iccBuff, &line[55], 7); //remake iccBuff
										iccBuff[7] = '\0';
										tok = SDL_strtok_r(iccBuff,".",&saveptr);
										if(tok!=NULL){
											tok = SDL_strtok_r(NULL,"E",&saveptr);
											if(tok!=NULL){
												nd->tran[tranInd].icc.exponent = (int8_t)SDL_atoi(tok);
												gammaICC = gammaICC / powf(10.0f,(float)(nd->tran[tranInd].icc.exponent));
												nd->tran[tranInd].icc.format = 1;
												nd->tran[tranInd].icc.format |= (uint16_t)(1U << 4); //exponent flag
												//SDL_Log("ICC in exponent form: %s, exponent: %i\n",line,nd->tran[tranInd].icc.exponent);
											}
										}
									}
								}else if(hasExp){
									//we missed parsing the exponent...
									//assume value was something like '3E9'
									SDL_memcpy(iccBuff, &line[55], 7); //remake iccBuff
									iccBuff[7] = '\0';
									tok = SDL_strtok_r(iccBuff,"E",&saveptr);
									if(tok!=NULL){
										tok = SDL_strtok_r(NULL,"",&saveptr); //get the remaining part of the string (only get past here if the value was expressed in exponent form)
										if(tok!=NULL){
											nd->tran[tranInd].icc.exponent = (int8_t)SDL_atoi(tok);
											gammaICC = gammaICC / powf(10.0f,(float)(nd->tran[tranInd].icc.exponent));
											nd->tran[tranInd].icc.format = 1;
											nd->tran[tranInd].icc.format |= (uint16_t)(1U << 4); //exponent flag
											//SDL_Log("ICC in exponent form: %s, exponent: %i\n",line,nd->tran[tranInd].icc.exponent);
										}
									}
								}
							}

							//gamma conversion coeff: check for special value type
							nd->tran[tranInd].icc.err=0;
							tok = SDL_strtok_r(icceBuff, " ",&saveptr);
							if(tok!=NULL){
								if(SDL_strcmp(tok,"GT")==0){
									nd->tran[tranInd].icc.format |= (uint16_t)(VALUETYPE_GREATERTHAN << 5);
								}else if(SDL_strcmp(tok,"GT")==0){
									nd->tran[tranInd].icc.format |= (uint16_t)(VALUETYPE_GREATERTHAN << 5);
								}else if(SDL_strcmp(tok,"GE")==0){
									nd->tran[tranInd].icc.format |= (uint16_t)(VALUETYPE_GREATEROREQUALTHAN << 5);
								}else if(SDL_strcmp(tok,"LT")==0){
									nd->tran[tranInd].icc.format |= (uint16_t)(VALUETYPE_LESSTHAN << 5);
								}else if(SDL_strcmp(tok,"LE")==0){
									nd->tran[tranInd].icc.format |= (uint16_t)(VALUETYPE_LESSOREQUALTHAN << 5);
								}else if(SDL_strcmp(tok,"AP")==0){
									nd->tran[tranInd].icc.format |= (uint16_t)(VALUETYPE_APPROX << 5);
								}else if(SDL_strcmp(tok,"?")==0){
									nd->tran[tranInd].icc.format |= (uint16_t)(VALUETYPE_UNKNOWN << 5);
								}else{
									nd->tran[tranInd].icc.err=(uint8_t)SDL_atoi(icceBuff);
								}
							}
							
							//gamma multipolarity
							nd->tran[tranInd].numMultipoles = 0;
							tok = SDL_strtok_r(mBuff," ",&saveptr);
							if(tok != NULL){
								uint8_t tentative = 0;
								uint8_t derived = 0;
								//SDL_Log("%s\n",tok);
								nd->tran[tranInd].multipole[0] = 0; //default
								for(int i=0;i<(int)SDL_strlen(tok);i++){
									if(nd->tran[tranInd].numMultipoles >= MAXMULTPERLEVEL){
										SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"parseENSDFFile - too many multipoles in string: %s\n",tok);
										return -1;
									}
									if(tok[i]=='('){
										tentative = 1;
										if(i == 0){
											nd->tran[tranInd].multipole[nd->tran[tranInd].numMultipoles] |= (uint8_t)(TENTATIVEMULT_YES << 5);
										}
									}else if(tok[i]==')'){
										tentative = 0;
									}else if(tok[i]=='['){
										derived = 1;
										if(i == 0){
											nd->tran[tranInd].multipole[nd->tran[tranInd].numMultipoles] |= (uint8_t)(TENTATIVEMULT_DERIVED << 5U);
										}
									}else if(tok[i]==']'){
										derived = 0;
									}else if((tok[i]=='+')||(tok[i]==',')){
										nd->tran[tranInd].numMultipoles++;
										nd->tran[tranInd].multipole[nd->tran[tranInd].numMultipoles] = 0; //default
										if(tentative){
											nd->tran[tranInd].multipole[nd->tran[tranInd].numMultipoles] |= (uint8_t)(TENTATIVEMULT_YES << 5);
										}else if(derived){
											nd->tran[tranInd].multipole[nd->tran[tranInd].numMultipoles] |= (uint8_t)(TENTATIVEMULT_DERIVED << 5);
										}else{
											nd->tran[tranInd].multipole[nd->tran[tranInd].numMultipoles] |= (uint8_t)(TENTATIVEMULT_NONE << 5);
										}
									}else if(tok[i]=='E'){
										nd->tran[tranInd].multipole[nd->tran[tranInd].numMultipoles] &= (uint8_t)(~(uint8_t)(1U)); //unset
									}else if(tok[i]=='M'){
										nd->tran[tranInd].multipole[nd->tran[tranInd].numMultipoles] |= (uint8_t)(1U);
									}else if(tok[i]=='D'){
										//set M1 as placeholder value
										nd->tran[tranInd].multipole[nd->tran[tranInd].numMultipoles] |= (uint8_t)(1U);
										nd->tran[tranInd].multipole[nd->tran[tranInd].numMultipoles] |= (uint8_t)((uint8_t)(1U) << 1);
										//specify that assignment is 'D'
										nd->tran[tranInd].multipole[nd->tran[tranInd].numMultipoles] |= (uint8_t)(1U << 7);
									}else if(tok[i]=='Q'){
										//set E2 as placeholder value
										nd->tran[tranInd].multipole[nd->tran[tranInd].numMultipoles] &= (uint8_t)(~(uint8_t)(1U)); //unset
										nd->tran[tranInd].multipole[nd->tran[tranInd].numMultipoles] |= (uint8_t)((uint8_t)(2U) << 1);
										//specify that assignment is 'Q'
										nd->tran[tranInd].multipole[nd->tran[tranInd].numMultipoles] |= (uint8_t)(1U << 7);
									}else if(tok[i]=='O'){
										//set E3 as placeholder value
										nd->tran[tranInd].multipole[nd->tran[tranInd].numMultipoles] &= (uint8_t)(~(uint8_t)(1U)); //unset
										nd->tran[tranInd].multipole[nd->tran[tranInd].numMultipoles] |= (uint8_t)((uint8_t)(3U) << 1);
										//specify that assignment is 'O' (octupole)
										nd->tran[tranInd].multipole[nd->tran[tranInd].numMultipoles] |= (uint8_t)(1U << 7);
									}else if(SDL_isdigit(tok[i])){
										//set multipole order
										nd->tran[tranInd].multipole[nd->tran[tranInd].numMultipoles] |= (uint8_t)(((uint8_t)(tok[i] - '0') & 15U) << 1);
									}
								}
								nd->tran[tranInd].numMultipoles++;
								//SDL_Log("Number of multipoles: %u\n",nd->tran[tranInd].numMultipoles);
							}else{
								//recopy buffer
								SDL_memcpy(mBuff, &line[31], 10);
								mBuff[10] = '\0';
								if(!SDL_isspace(mBuff[0])){
									//string with no preceding or trailing spaces
									SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION,"Unhandled multipolarity string: %s\n",mBuff);
									SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION,"  Line: %s\n",line);
								}
							}

							//gamma mixing ratio
							float gammaDelta = (float)SDL_atof(deltaBuff);
							//get the number of sig figs
							nd->tran[tranInd].delta.format = 0; //default
							//SDL_Log("deltaBuff: %s\n",deltaBuff);
							//check for presence of exponent
							hasExp = 0;
							for(size_t i=0; i<SDL_strlen(deltaBuff);i++){
								if(deltaBuff[i]=='E'){
									hasExp = 1;
									break;
								}
							}
							tok = SDL_strtok_r(deltaBuff,".",&saveptr);
							if(tok!=NULL){
								//SDL_Log("tok_1: %s\n",tok);
								tok = SDL_strtok_r(NULL,"E",&saveptr); //some values are specified with exponents
								if(tok!=NULL){
									//SDL_Log("tok_2: %s\n",tok);
									nd->tran[tranInd].delta.format = (uint16_t)SDL_strlen(tok);
									//check for trailing empty spaces
									for(uint16_t i=0;i<nd->tran[tranInd].delta.format;i++){
										if(SDL_isspace(tok[i])){
											nd->tran[tranInd].delta.format = i;
											break;
										}
									}
									//SDL_Log("format: %u\n",nd->tran[tranInd].delta.format);
									tok = SDL_strtok_r(NULL,"",&saveptr); //get the remaining part of the string (only get past here if the value was expressed in exponent form)
									if(tok!=NULL){
										//value was in exponent format
										nd->tran[tranInd].delta.exponent = (int8_t)SDL_atoi(tok);
										gammaDelta = gammaDelta / powf(10.0f,(float)(nd->tran[tranInd].delta.exponent));
										if(nd->tran[tranInd].delta.format > 15U){
											nd->tran[tranInd].delta.format = 15U; //only 4 bits available for precision
										}
										nd->tran[tranInd].delta.format |= (uint16_t)(1U << 4); //exponent flag
										//SDL_Log("mixing ratio in exponent form: %s, value: %f, exponent: %i\n",line,(double)gammaDelta,nd->tran[tranInd].delta.exponent);
									}else if(hasExp){
										//we missed parsing the exponent...
										//assume value was something like '3.E9', in which case the exponent was
										//earlier parsed as the format instead
										SDL_memcpy(deltaBuff, &line[41], 8); //remake deltaBuff
										deltaBuff[8] = '\0';
										tok = SDL_strtok_r(deltaBuff,".",&saveptr);
										if(tok!=NULL){
											tok = SDL_strtok_r(NULL,"E",&saveptr);
											if(tok!=NULL){
												nd->tran[tranInd].delta.exponent = (int8_t)SDL_atoi(tok);
												gammaDelta = gammaDelta / powf(10.0f,(float)(nd->tran[tranInd].delta.exponent));
												nd->tran[tranInd].delta.format = 1;
												nd->tran[tranInd].delta.format |= (uint16_t)(1U << 4); //exponent flag
												//SDL_Log("mixing ratio in exponent form: %s, exponent: %i\n",line,nd->tran[tranInd].delta.exponent);
											}
										}
									}
								}
							}

							//gamma mixing ratio: check for special value type
							nd->tran[tranInd].delta.err=0;
							tok = SDL_strtok_r(deltaeBuff, " ",&saveptr);
							if(tok!=NULL){
								if(SDL_strcmp(tok,"GT")==0){
									nd->tran[tranInd].delta.format |= (uint16_t)(VALUETYPE_GREATERTHAN << 5);
								}else if(SDL_strcmp(tok,"GT")==0){
									nd->tran[tranInd].delta.format |= (uint16_t)(VALUETYPE_GREATERTHAN << 5);
								}else if(SDL_strcmp(tok,"GE")==0){
									nd->tran[tranInd].delta.format |= (uint16_t)(VALUETYPE_GREATEROREQUALTHAN << 5);
								}else if(SDL_strcmp(tok,"LT")==0){
									nd->tran[tranInd].delta.format |= (uint16_t)(VALUETYPE_LESSTHAN << 5);
								}else if(SDL_strcmp(tok,"LE")==0){
									nd->tran[tranInd].delta.format |= (uint16_t)(VALUETYPE_LESSOREQUALTHAN << 5);
								}else if(SDL_strcmp(tok,"AP")==0){
									nd->tran[tranInd].delta.format |= (uint16_t)(VALUETYPE_APPROX << 5);
								}else if(SDL_strcmp(tok,"?")==0){
									nd->tran[tranInd].delta.format |= (uint16_t)(VALUETYPE_UNKNOWN << 5);
								}else{
									if(deltaeBuff[0]=='+'){
										//asymmetric errors
										//SDL_Log("aysmmetric err: %s\n",deltaeBuff);
										tok = SDL_strtok_r(deltaeBuff, "-",&saveptr);
										if(tok != NULL){
											nd->tran[tranInd].delta.err = (uint8_t)SDL_atoi(tok); //positive error
											tok = SDL_strtok_r(NULL, "",&saveptr); //get rest of the string
											if(tok!=NULL){
												uint16_t negErr = ((uint16_t)SDL_atoi(tok) & 127U); //negative error
												//SDL_Log("neg err: %u\n",negErr);
												nd->tran[tranInd].delta.format |= (uint16_t)(VALUETYPE_ASYMERROR << 5);
												nd->tran[tranInd].delta.format |= (uint16_t)(negErr << 9);
											}
										}
									}else if(deltaeBuff[0]=='-'){
										//asymmetric errors, negative error first
										//SDL_Log("aysmmetric err: %s\n",deltaeBuff);
										tok = SDL_strtok_r(deltaeBuff, "+",&saveptr);
										if((tok != NULL)&&(SDL_strlen(tok)>1)){
											uint16_t negErr = ((uint16_t)SDL_atoi(tok+1) & 127U); //negative error
											//SDL_Log("neg err: %u\n",negErr);
											nd->tran[tranInd].delta.format |= (uint16_t)(VALUETYPE_ASYMERROR << 5);
											nd->tran[tranInd].delta.format |= (uint16_t)(negErr << 9);
											tok = SDL_strtok_r(NULL, "",&saveptr); //get rest of the string
											if(tok!=NULL){
												nd->tran[tranInd].delta.err = (uint8_t)SDL_atoi(tok); //positive error
											}
										}
									}else{
										nd->tran[tranInd].delta.err=(uint8_t)SDL_atoi(deltaeBuff);
									}
								}
							}

							nd->tran[tranInd].intensity.val=gammaI;
							nd->tran[tranInd].icc.val=gammaICC;
							if(gammaICC > 0.0f){
								//flag that the nuclide has ICC data
								nd->nuclData[nd->numNucl].flags |= (1U << 2);
							}
							nd->tran[tranInd].delta.val=gammaDelta;
							if(gammaDelta != 0.0f){
								//flag that the nuclide has mixing ratio data
								nd->nuclData[nd->numNucl].flags |= (1U << 3);
							}
							nd->levels[nd->numLvls-1].numTran++;
							nd->numTran++;
							if(nd->numTran >= MAXNUMTRAN){
								SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"number of parsed transitions exceeds the maximum (%u)!\n",MAXNUMTRAN);
  							exit(-1);	
							}
								
						}else if(SDL_strcmp(typebuff+1," G")==0){
							//check for other properties not specified in the main record
							uint32_t tranInd = nd->levels[nd->numLvls-1].firstTran + (uint32_t)(nd->levels[nd->numLvls-1].numTran - 1);
							char gBuff[80],tval[80];
							SDL_strlcpy(gBuff,line,80);
							tok=SDL_strtok_r(gBuff," $={},",&saveptr);
							while(tok != NULL){
								SDL_strlcpy(tval,tok,80);
								if(SDL_strcmp(tval,"CC")==0){
									//SDL_Log("Found conversion coefficient in line: %s\n",line);
									currentLineIsGamProp = 1;
									if(nd->tran[tranInd].icc.val == 0.0f){
										tok = SDL_strtok_r(NULL," $={},",&saveptr);
										if(tok!=NULL){
											SDL_strlcpy(tval,tok,80);
											//SDL_Log("tval: %s\n",tval);
											nd->tran[tranInd].icc.val = (float)SDL_atof(tval);
											//flag that the nuclide has ICC data
											nd->nuclData[nd->numNucl].flags |= (1U << 2);
											//check for presence of exponent
											uint8_t hasExp = 0;
											for(size_t i=0; i<SDL_strlen(tval);i++){
												if(tval[i]=='E'){
													hasExp = 1;
													break;
												}
											}
											char *saveptr2 = NULL;
											char *tok2 = SDL_strtok_r(tval,".",&saveptr2);
											if(tok2!=NULL){
												//SDL_Log("tok2_1: %s\n",tok);
												tok2 = SDL_strtok_r(NULL,"E",&saveptr2); //some values are specified with exponents
												if(tok2!=NULL){
													//SDL_Log("tok2_2: %s\n",tok2);
													nd->tran[tranInd].icc.format = (uint16_t)SDL_strlen(tok2);
													//check for trailing empty spaces
													for(uint16_t i=0;i<nd->tran[tranInd].icc.format;i++){
														if(SDL_isspace(tok2[i])){
															nd->tran[tranInd].icc.format = i;
															break;
														}
													}
													if(nd->tran[tranInd].icc.format > 15U){
														nd->tran[tranInd].icc.format = 15U; //only 4 bits available for precision
													}
													//SDL_Log("format: %u\n",nd->tran[tranInd].icc.format);
													tok2 = SDL_strtok_r(NULL,"",&saveptr2); //get the remaining part of the string (only get past here if the value was expressed in exponent form)
													if(tok2!=NULL){
														//SDL_Log("ICC in exponent form: %s\n",line);
														//value was in exponent format
														nd->tran[tranInd].icc.exponent = (int8_t)SDL_atoi(tok2);
														nd->tran[tranInd].icc.val = nd->tran[tranInd].icc.val / powf(10.0f,(float)(nd->tran[tranInd].icc.exponent));
														nd->tran[tranInd].icc.format |= (uint16_t)(1U << 4); //exponent flag
													}else if(hasExp){
														//we missed parsing the exponent...
														//assume value was something like '3.E9', in which case the exponent was
														//earlier parsed as the format instead
														SDL_strlcpy(tval,tok,80); //remake tval
														tok2 = SDL_strtok_r(tval,".",&saveptr2);
														if(tok2!=NULL){
															tok2 = SDL_strtok_r(NULL,"E",&saveptr2);
															if(tok2!=NULL){
																nd->tran[tranInd].icc.exponent = (int8_t)SDL_atoi(tok2);
																nd->tran[tranInd].icc.val = nd->tran[tranInd].icc.val / powf(10.0f,(float)(nd->tran[tranInd].icc.exponent));
																nd->tran[tranInd].icc.format = 1;
																nd->tran[tranInd].icc.format |= (uint16_t)(1U << 4); //exponent flag
																//SDL_Log("ICC in exponent form: %s, exponent: %u\n",line,nd->tran[tranInd].icc.exponent);
															}
														}
													}
												}else if(hasExp){
													//we missed parsing the exponent...
													//assume value was something like '3E9'
													SDL_strlcpy(tval,tok,80); //remake tval
													tok2 = SDL_strtok_r(tval,"E",&saveptr2);
													if(tok2!=NULL){
														tok2 = SDL_strtok_r(NULL,"",&saveptr2); //get the remaining part of the string (only get past here if the value was expressed in exponent form)
														if(tok2!=NULL){
															nd->tran[tranInd].icc.exponent = (int8_t)SDL_atoi(tok2);
															nd->tran[tranInd].icc.val = nd->tran[tranInd].icc.val / powf(10.0f,(float)(nd->tran[tranInd].icc.exponent));
															nd->tran[tranInd].icc.format = 1;
															nd->tran[tranInd].icc.format |= (uint16_t)(1U << 4); //exponent flag
															//SDL_Log("ICC in exponent form: %s, exponent: %i\n",line,nd->tran[tranInd].icc.exponent);
														}
													}
												}
											}
											tok = SDL_strtok_r(NULL," $={},",&saveptr);
											if(tok!=NULL){
												SDL_strlcpy(tval,tok,80);
												//SDL_Log("tok: %s\n",tok);
												if((tval[0]=='I')&&(SDL_strlen(tval) > 1)){
													nd->tran[tranInd].icc.err = (uint8_t)SDL_atoi(&tval[1]);
												}else if(SDL_isdigit(tval[0])){
													nd->tran[tranInd].icc.err = (uint8_t)SDL_atoi(tval);
												}
											}
										}
									}
								}else if(SDL_strcmp(tval,"FL")==0){
									//SDL_Log("Found final level specified in line: %s\n",line);
									currentLineIsGamProp = 1;
									tok = SDL_strtok_r(NULL," $={},",&saveptr);
									if(tok!=NULL){
										SDL_strlcpy(tval,tok,80);
										//SDL_Log("tval: %s\n",tval);
										uint32_t tlen = (uint32_t)SDL_strlen(tval);
										uint8_t finalLvlType = VALUETYPE_NUMBER;
										uint8_t finalLvlVar = 0;
										double finalLvlE = SDL_atof(tval);
										if((tlen>0)&&(SDL_isalpha(tval[0]))){
											if((tlen>1)&&(tval[1] == '+')){
												finalLvlType = VALUETYPE_PLUSX;
											}else{
												finalLvlType = VALUETYPE_X;
											}
											finalLvlVar = (uint8_t)tval[0];
											if(tlen > 2){
												finalLvlE = SDL_atof(&tval[2]);
											}
											//SDL_Log("variable: %c, energy: %f\n",finalLvlVar,finalLvlE);
										}else if((tlen < 80)&&(SDL_isalpha(tval[tlen-1]))){
											if((tlen>1)&&(tval[tlen-2] == '+')){
												finalLvlType = VALUETYPE_PLUSX;
											}else{
												finalLvlType = VALUETYPE_X;
											}
											finalLvlVar = (uint8_t)tval[tlen-1];
											//SDL_Log("variable: %c\n",finalLvlVar);
										}
										
										for(uint32_t lvlInd = (nd->numLvls-2); lvlInd >= nd->nuclData[nd->numNucl].firstLevel; lvlInd--){
											//SDL_Log("Fudge factor: %f\n",fudgeFactor);

											uint8_t lvlEValueType = (uint8_t)((nd->levels[lvlInd].energy.format >> 5U) & 15U);

											if(finalLvlType == lvlEValueType){
												if(finalLvlType == VALUETYPE_NUMBER){
													double eDiff = fabs(getRawValFromDB(&nd->levels[lvlInd].energy) - finalLvlE);
													if(eDiff <= 0.01){
														nd->tran[tranInd].finalLvlOffset = (uint16_t)((nd->numLvls-1) - lvlInd);
														//SDL_Log("finalLvlOffset 1: %u\n",nd->tran[tranInd].finalLvlOffset);
													}
													
												}else if(finalLvlType == VALUETYPE_PLUSX){
													uint8_t lvlVariable = (uint8_t)((nd->levels[lvlInd].energy.format >> 9U) & 127U);
													if(finalLvlVar == lvlVariable){
														//SDL_Log("variable: %c, energies: %f %f\n",lvlVariable,getRawValFromDB(&nd->levels[lvlInd].energy),finalLvlE);
														double eDiff = fabs(getRawValFromDB(&nd->levels[lvlInd].energy) - finalLvlE);
														if(eDiff <= 0.01){
															nd->tran[tranInd].finalLvlOffset = (uint16_t)((nd->numLvls-1) - lvlInd);
															//SDL_Log("finalLvlOffset 2: %u\n",nd->tran[tranInd].finalLvlOffset);
														}
													}
												}else if(finalLvlType == VALUETYPE_X){
													uint8_t lvlVariable = (uint8_t)((nd->levels[lvlInd].energy.format >> 9U) & 127U);
													if(finalLvlVar == lvlVariable){
														nd->tran[tranInd].finalLvlOffset = (uint16_t)((nd->numLvls-1) - lvlInd);
														//SDL_Log("finalLvlOffset 3: %u\n",nd->tran[tranInd].finalLvlOffset);
													}
												}else{
													SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION,"Unimplemented final level parsing for line: %s\n",line);
												}
												
											}
											
											if(lvlInd == 0){
												break; //handle rare integer overflow case
											}
										}
									}
								}
								if(tok!=NULL){
									tok = SDL_strtok_r(NULL," $={},",&saveptr);
								}
							}
						}
					}

					if(currentLineIsGamProp == 0){
						if(nd->nuclData[nd->numNucl].numLevels>0){ //check that indices are valid
							if(SDL_strcmp(typebuff+1,"cG")==0){
								//comment on the current gamma
								//SDL_Log("line: %s\n",line);

								//find the beginning of the comment (remove leading spaces)
								int32_t len = (int32_t)SDL_strlen(line) - 9;
								int32_t comBufStart = 0;
								for(int32_t i=0; i<len; i++){
									if(SDL_isspace(line[9+i])){
										comBufStart++;
									}else{
										break;
									}
								}

								char *comBuff=(char*)SDL_calloc(1,ENSDF_LINE_SIZE);
								SDL_memcpy(comBuff, &line[9+comBufStart], SDL_strlen(line) - 9);
								comBuff[SDL_strlen(line) - 9] = '\0';
								len = (int32_t)SDL_strlen(comBuff); //length of the comment
								//SDL_Log("comBuff: %s, len: %u\n",comBuff,len);

								//remove all repeat spaces from the comment (some are formatted very weirdly)
								for(int32_t i=(len-2); i>=0; i--){
									if((SDL_isspace(comBuff[i]))&&(SDL_isspace(comBuff[i+1]))){
										//shift all characters back by one
										for(int32_t j=i; j<(len-1); j++){
											comBuff[j] = comBuff[j+1];
										}
										len--; //correct the comment length
									}else if((i > 0)&&((comBuff[i-1] == '$')&&(SDL_isspace(comBuff[i])))){
										//Cannot have spaces after $ (comment type identifier)
										//shift all characters back by one
										for(int32_t j=i; j<(len-1); j++){
											comBuff[j] = comBuff[j+1];
										}
										len--; //correct the comment length
									}
								}
								comBuff[len] = '\0';

								//pre-process to clean up formatting
								if(len > 0){
									char *modComBuff;
									modComBuff = findReplaceAllUTF8("M,MR$","M$",comBuff);
									SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
									SDL_free(modComBuff);
									modComBuff = findReplaceAllUTF8("M,MR ","M$",comBuff);
									SDL_strlcpy(comBuff,modComBuff,ENSDF_LINE_SIZE-10);
									SDL_free(modComBuff);
									len = (int32_t)SDL_strlen(comBuff); //new length of the comment
								}

								//SDL_Log("comBuff: %s, len: %u\n",comBuff,len);
								if(len >= 1){

									uint32_t tranInd = nd->levels[nd->numLvls-1].firstTran + (uint32_t)(nd->levels[nd->numLvls-1].numTran - 1);

									//figure out the comment type
									//(and only allow one comment of each type)
									if((len >=3)&&((SDL_strncmp(comBuff,"E$",2)==0)||(SDL_strncmp(comBuff,"E ",2)==0))){
										if(!(nd->tran[tranInd].hasComment & (uint8_t)(1U << TCOMMENT_EGAMMA))){
											nd->tran[tranInd].hasComment |= (uint8_t)(1U << TCOMMENT_EGAMMA);
											tranComLineIsGood = 2; //new comment
											comBuff[1] = '$'; comBuff[2] = (char)SDL_toupper(comBuff[2]); //enforce standard formatting
										}else{
											tranComLineIsGood = 0;
										}
									}else if((len >=3)&&((SDL_strncmp(comBuff,"M$",2)==0)||(SDL_strncmp(comBuff,"M ",2)==0))){
										if(!(nd->tran[tranInd].hasComment & (uint8_t)(1U << TCOMMENT_MGAMMA))){
											nd->tran[tranInd].hasComment |= (uint8_t)(1U << TCOMMENT_MGAMMA);
											tranComLineIsGood = 2; //new comment
											comBuff[1] = '$'; comBuff[2] = (char)SDL_toupper(comBuff[2]); //enforce standard formatting
										}else{
											tranComLineIsGood = 0;
										}
									}else if((len >=4)&&(SDL_strncmp(comBuff,"RI",2)==0)){
										if(!(nd->tran[tranInd].hasComment & (uint8_t)(1U << TCOMMENT_IGAMMA))){
											nd->tran[tranInd].hasComment |= (uint8_t)(1U << TCOMMENT_IGAMMA);
											tranComLineIsGood = 2; //new comment
											comBuff[2] = '$'; comBuff[3] = (char)SDL_toupper(comBuff[3]); //enforce standard formatting
										}else{
											tranComLineIsGood = 0;
										}
									}else if((len >=4)&&(SDL_strncmp(comBuff,"MR",2)==0)){
										if(!(nd->tran[tranInd].hasComment & (uint8_t)(1U << TCOMMENT_DELTA))){
											nd->tran[tranInd].hasComment |= (uint8_t)(1U << TCOMMENT_DELTA);
											tranComLineIsGood = 2; //new comment
											comBuff[2] = '$'; comBuff[3] = (char)SDL_toupper(comBuff[3]); //enforce standard formatting
										}else{
											tranComLineIsGood = 0;
										}
									}else if(SDL_strncmp(comBuff,"$",1)==0){
										tranComLineIsGood = 0;
									}

									if(tranComLineIsGood > 0){

										//remove trailing spaces from comment
										for(int32_t i=(int32_t)(len-1); i>0; i--){
											if(SDL_isspace(comBuff[i])){
												comBuff[i] = '\0';
												len = i;
											}else{
												break;
											}
										}

										//SDL_Log("comBuff2: %s, len: %u, tranComLineIsGood: %u\n",comBuff,len,tranComLineIsGood);
										
										cleanCommentStr(comBuff); //use proper unicode symbols
										len = (int32_t)SDL_strlen(comBuff); //figure out length of the comment after modification

										//SDL_Log("comBuff3: %s, len: %u, tranComLineIsGood: %u\n",comBuff,len,tranComLineIsGood);
										
										//SDL_Log("%u %u\n",nd->ensdfStrBufLen,len);
										if((nd->ensdfStrBufLen + (uint32_t)(len + 1)) <= ENSDFSTRBUFSIZE){
											if(tranComLineIsGood == 2){
												//new comment, make sure that the previous comment ends with a period
												if(nd->ensdfStrBufLen >= 2){
													if(nd->ensdfStrBuf[nd->ensdfStrBufLen-1] == '\0'){
														if(nd->ensdfStrBuf[nd->ensdfStrBufLen-2] == ','){
															nd->ensdfStrBuf[nd->ensdfStrBufLen-2] = '.'; //fix comments that end with a comma (eg. 116Ag (6-) isomer spin-parity)
														}else if(nd->ensdfStrBuf[nd->ensdfStrBufLen-2] != '.'){
															nd->ensdfStrBuf[nd->ensdfStrBufLen-1] = '.';
															nd->ensdfStrBuf[nd->ensdfStrBufLen] = '\0';
															nd->ensdfStrBufLen++;
														}
													}else{
														SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION,"unusual ENSDF comment end: %c\n",nd->ensdfStrBuf[nd->ensdfStrBufLen-1]);
													}
												}
											}
											//copy comment to buffer
											SDL_strlcpy(&nd->ensdfStrBuf[nd->ensdfStrBufLen],comBuff,(size_t)(len+1));
											if(nd->tran[tranInd].commentStrBufStartPos == MAX_UINT32_VAL){
												//this transition doesn't have any comments yet
												nd->tran[tranInd].commentStrBufStartPos = nd->ensdfStrBufLen;
											}else if(tranComLineIsGood == 1){
												//transition comment is being continued from the previous line,
												//(this is also not the first line of the comment, otherwise tranComLineIsGood == 2)
												//remove the null terminator (replace with space)
												nd->ensdfStrBuf[nd->ensdfStrBufLen-1] = ' ';
											}
											nd->ensdfStrBufLen += (uint32_t)(len+1);
										}else{
											SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"cannot parse transition comment, buffer size is too small (%u)!\n",ENSDFSTRBUFSIZE);
											exit(-1);	
										}

										if(tranComLineIsGood == 2){
											tranComLineIsGood = 1; //first line of the new comment is finished
										}

									}
								}

								SDL_free(comBuff);

							}else{
								tranComLineIsGood = 0; //possible non-comment line in-between two comments
							}
						}
					}else{
						tranComLineIsGood = 0; //possible decay mode in-between two comments
					}
					//SDL_Log("Done parsing gamma line.\n");

					//add Q-values and separation energies
					if(SDL_strcmp(typebuff,"  Q")==0){
						if(firstQLine==1){
							//parse the beta Q-value
							char qbBuff[11];
							SDL_memcpy(qbBuff, &line[9], 10);
							for(uint8_t i=1;i<10;i++){
								if((SDL_isspace(qbBuff[i])) && (!(SDL_isspace(qbBuff[i-1])))){
									qbBuff[i] = '\0'; //terminate string at first trailing space
								}else if(i==9){
									qbBuff[10] = '\0'; //terminate string at end
								}
							}
							char qbErrBuff[3];
							SDL_memcpy(qbErrBuff, &line[19], 2);
							qbErrBuff[2] = '\0';

							nd->nuclData[nd->numNucl].qbeta.val = (float)SDL_atof(qbBuff);
							if(SDL_strcmp(qbErrBuff,"SY")==0){
								nd->nuclData[nd->numNucl].qbeta.err = 255; //systematic
							}else if(SDL_strcmp(qbErrBuff,"CA")==0){
								nd->nuclData[nd->numNucl].qbeta.err = 254; //calculated
							}else if(SDL_strcmp(qbErrBuff,"AP")==0){
								nd->nuclData[nd->numNucl].qbeta.err = 253; //approximate
							}else if(SDL_strcmp(qbErrBuff,"  ")!=0){
								nd->nuclData[nd->numNucl].qbeta.err = (uint8_t)SDL_atoi(qbErrBuff);
								if(nd->nuclData[nd->numNucl].qbeta.err == 0){
									SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION,"unexpected Q(beta) string: %s\n",qbErrBuff);
									SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION,"in line: %s\n",line);
								}
							}
							nd->nuclData[nd->numNucl].qbeta.unit = VALUE_UNIT_KEV;

							//correct improperly formatted values in ENSDF
							if(((nd->nuclData[nd->numNucl].N == 121)&&(nd->nuclData[nd->numNucl].Z == 89)) || ((nd->nuclData[nd->numNucl].N == 122)&&(nd->nuclData[nd->numNucl].Z == 92)) || ((nd->nuclData[nd->numNucl].N == 12)&&(nd->nuclData[nd->numNucl].Z == 19)) || ((nd->nuclData[nd->numNucl].N == 78)&&(nd->nuclData[nd->numNucl].Z == 71))){
								if(nd->nuclData[nd->numNucl].qbeta.val > 4000.0f){
									//210Ac, 214U, 31K, 149Lu values are improperly signed (as of June 2025 ENSDF)		
									nd->nuclData[nd->numNucl].qbeta.val *= -1.0f;
								}
							}

							//handle expoenents
							tok = SDL_strtok_r(qbBuff,".",&saveptr);
							if(tok!=NULL){
								//SDL_Log("%s\n",tok);
								tok = SDL_strtok_r(NULL,"E+",&saveptr);
								if(tok!=NULL){
									//SDL_Log("%s\n",tok);
									nd->nuclData[nd->numNucl].qbeta.format = (uint16_t)SDL_strlen(tok);
									if(nd->nuclData[nd->numNucl].qbeta.format > 15U){
										nd->nuclData[nd->numNucl].qbeta.format = 15U; //only 4 bits available for precision
									}
									tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string (the part after the exponent, if it exists)
									if(tok!=NULL){
										//value was in exponent format
										nd->nuclData[nd->numNucl].qbeta.exponent = (int8_t)SDL_atoi(tok);
										//SDL_Log("%s, parsed to %i\n",tok,nd->nuclData[nd->numNucl].qbeta.exponent);
										nd->nuclData[nd->numNucl].qbeta.val = nd->nuclData[nd->numNucl].qbeta.val / powf(10.0f,(float)(nd->nuclData[nd->numNucl].qbeta.exponent));
										nd->nuclData[nd->numNucl].qbeta.format |= (uint16_t)(1U << 4); //exponent flag
									}
								}else{
									tok = SDL_strtok_r(qbBuff,"E",&saveptr);
									if(tok!=NULL){
										tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string (the part after the exponent, if it exists)
										if(tok!=NULL){
											//value was in exponent format
											nd->nuclData[nd->numNucl].qbeta.exponent = (int8_t)SDL_atoi(tok);
											//SDL_Log("%s, parsed to %i\n",tok,nd->nuclData[nd->numNucl].qbeta.exponent);
											nd->nuclData[nd->numNucl].qbeta.val = nd->nuclData[nd->numNucl].qbeta.val / powf(10.0f,(float)(nd->nuclData[nd->numNucl].qbeta.exponent));
											nd->nuclData[nd->numNucl].qbeta.format |= (uint16_t)(1U << 4); //exponent flag
										}
									}
								}
							}

							//parse the neutron sep energy
							char nsBuff[9];
							SDL_memcpy(nsBuff, &line[21], 8);
							for(uint8_t i=1;i<8;i++){
								if((SDL_isspace(nsBuff[i])) && (!(SDL_isspace(nsBuff[i-1])))){
									nsBuff[i] = '\0'; //terminate string at first trailing space
								}else if(i==7){
									nsBuff[8] = '\0'; //terminate string at end
								}
							}
							char nsErrBuff[3];
							SDL_memcpy(nsErrBuff, &line[29], 2);
							nsErrBuff[2] = '\0';

							nd->nuclData[nd->numNucl].sn.val = (float)SDL_atof(nsBuff);
							if(SDL_strcmp(nsErrBuff,"SY")==0){
								nd->nuclData[nd->numNucl].sn.err = 255; //systematic
							}else if(SDL_strcmp(nsErrBuff,"CA")==0){
								nd->nuclData[nd->numNucl].sn.err = 254; //calculated
							}else if(SDL_strcmp(nsErrBuff,"AP")==0){
								nd->nuclData[nd->numNucl].sn.err = 253; //approximate
							}else if(SDL_strcmp(nsErrBuff,"  ")!=0){
								nd->nuclData[nd->numNucl].sn.err = (uint8_t)SDL_atoi(nsErrBuff);
								if(nd->nuclData[nd->numNucl].sn.err == 0){
									SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION,"unexpected S(n) string: %s\n",nsErrBuff);
									SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION,"in line: %s\n",line);
								}
							}
							nd->nuclData[nd->numNucl].sn.unit = VALUE_UNIT_KEV;

							//correct improperly formatted values in ENSDF
							if((nd->nuclData[nd->numNucl].N + nd->nuclData[nd->numNucl].Z)==105){
								if(nd->nuclData[nd->numNucl].sn.val < 0.0f){
									//improper sign on A=105 evaluation (as of June 2025 ENSDF)
									nd->nuclData[nd->numNucl].sn.val = SDL_fabsf(nd->nuclData[nd->numNucl].sn.val);
								}
							}
							uint8_t badExpFlag = 0;
							if(nd->nuclData[nd->numNucl].sn.val > 1000000.0f){
								//186Tl has an improperly specified exponent (as of June 2025 ENSDF)
								badExpFlag = 1;
							}

							//handle expoenents
							tok = SDL_strtok_r(nsBuff,".",&saveptr);
							if(tok!=NULL){
								//SDL_Log("%s\n",tok);
								tok = SDL_strtok_r(NULL,"E+",&saveptr);
								if(tok!=NULL){
									//SDL_Log("%s\n",tok);
									nd->nuclData[nd->numNucl].sn.format = (uint16_t)SDL_strlen(tok);
									if(nd->nuclData[nd->numNucl].sn.format > 15U){
										nd->nuclData[nd->numNucl].sn.format = 15U; //only 4 bits available for precision
									}
									tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string (the part after the exponent, if it exists)
									if(tok!=NULL){
										//value was in exponent format
										nd->nuclData[nd->numNucl].sn.exponent = (int8_t)SDL_atoi(tok);
										//SDL_Log("%s, parsed to %i\n",tok,nd->nuclData[nd->numNucl].sn.exponent);
										nd->nuclData[nd->numNucl].sn.val = nd->nuclData[nd->numNucl].sn.val / powf(10.0f,(float)(nd->nuclData[nd->numNucl].sn.exponent));
										nd->nuclData[nd->numNucl].sn.format |= (uint16_t)(1U << 4); //exponent flag
									}
								}else{
									tok = SDL_strtok_r(nsBuff,"E",&saveptr);
									if(tok!=NULL){
										tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string (the part after the exponent, if it exists)
										if(tok!=NULL){
											//value was in exponent format
											nd->nuclData[nd->numNucl].sn.exponent = (int8_t)SDL_atoi(tok);
											//SDL_Log("%s, parsed to %i\n",tok,nd->nuclData[nd->numNucl].sn.exponent);
											nd->nuclData[nd->numNucl].sn.val = nd->nuclData[nd->numNucl].sn.val / powf(10.0f,(float)(nd->nuclData[nd->numNucl].sn.exponent));
											if(badExpFlag == 0){
												nd->nuclData[nd->numNucl].sn.format |= (uint16_t)(1U << 4); //exponent flag
											}
										}
									}
								}
							}
							//correct improperly formatted values in ENSDF
							if((nd->nuclData[nd->numNucl].N == 96)&&(nd->nuclData[nd->numNucl].Z == 77)){
								if(nd->nuclData[nd->numNucl].sn.val < 3.0f){
									//173Ir value is improperly formatted (as of June 2025 ENSDF)		
									nd->nuclData[nd->numNucl].sn.exponent = 4;
									nd->nuclData[nd->numNucl].sn.format = 4;
									nd->nuclData[nd->numNucl].sn.format |= (uint16_t)(1U << 4); //exponent flag
								}
							}

							//parse the proton sep energy
							char psBuff[9];
							SDL_memcpy(psBuff, &line[31], 8);
							for(uint8_t i=1;i<8;i++){
								if((SDL_isspace(psBuff[i])) && (!(SDL_isspace(psBuff[i-1])))){
									psBuff[i] = '\0'; //terminate string at first trailing space
								}else if(i==7){
									psBuff[8] = '\0'; //terminate string at end
								}
							}
							char psErrBuff[3];
							SDL_memcpy(psErrBuff, &line[39], 2);
							psErrBuff[2] = '\0';

							nd->nuclData[nd->numNucl].sp.val = (float)SDL_atof(psBuff);
							if(SDL_strcmp(psErrBuff,"SY")==0){
								nd->nuclData[nd->numNucl].sp.err = 255; //systematic
							}else if(SDL_strcmp(psErrBuff,"CA")==0){
								nd->nuclData[nd->numNucl].sp.err = 254; //calculated
							}else if(SDL_strcmp(psErrBuff,"AP")==0){
								nd->nuclData[nd->numNucl].sp.err = 253; //approximate
							}else if(SDL_strcmp(psErrBuff,"  ")!=0){
								nd->nuclData[nd->numNucl].sp.err = (uint8_t)SDL_atoi(psErrBuff);
								if(nd->nuclData[nd->numNucl].sp.err == 0){
									SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION,"unexpected S(p) string: %s\n",psErrBuff);
									SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION,"in line: %s\n",line);
								}
							}
							nd->nuclData[nd->numNucl].sp.unit = VALUE_UNIT_KEV;

							//correct improperly formatted values in ENSDF
							if((nd->nuclData[nd->numNucl].N + nd->nuclData[nd->numNucl].Z)==105){
								if(nd->nuclData[nd->numNucl].sp.val < 0.0f){
									//improper sign on A=105 evaluation (as of June 2025 ENSDF)
									nd->nuclData[nd->numNucl].sp.val = SDL_fabsf(nd->nuclData[nd->numNucl].sp.val);
								}
							}
							if((nd->nuclData[nd->numNucl].N + nd->nuclData[nd->numNucl].Z)>40){
								if(nd->nuclData[nd->numNucl].Z > nd->nuclData[nd->numNucl].N){
									if(nd->nuclData[nd->numNucl].sp.val > 10000.0f){
										nd->nuclData[nd->numNucl].sp.val /= 10.0f; //incorrect decimal placement in ENSDF (eg. 99Sn)
									}
								}
							}

							//handle expoenents
							tok = SDL_strtok_r(psBuff,".",&saveptr);
							if(tok!=NULL){
								//SDL_Log("%s\n",tok);
								tok = SDL_strtok_r(NULL,"E+",&saveptr);
								if(tok!=NULL){
									//SDL_Log("%s\n",tok);
									nd->nuclData[nd->numNucl].sp.format = (uint16_t)SDL_strlen(tok);
									if(nd->nuclData[nd->numNucl].sp.format > 15U){
										nd->nuclData[nd->numNucl].sp.format = 15U; //only 4 bits available for precision
									}
									tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string (the part after the exponent, if it exists)
									if(tok!=NULL){
										//value was in exponent format
										nd->nuclData[nd->numNucl].sp.exponent = (int8_t)SDL_atoi(tok);
										//SDL_Log("%s, parsed to %i\n",tok,nd->nuclData[nd->numNucl].sp.exponent);
										nd->nuclData[nd->numNucl].sp.val = nd->nuclData[nd->numNucl].sp.val / powf(10.0f,(float)(nd->nuclData[nd->numNucl].sp.exponent));
										nd->nuclData[nd->numNucl].sp.format |= (uint16_t)(1U << 4); //exponent flag
									}
								}else{
									tok = SDL_strtok_r(psBuff,"E",&saveptr);
									if(tok!=NULL){
										tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string (the part after the exponent, if it exists)
										if(tok!=NULL){
											//value was in exponent format
											nd->nuclData[nd->numNucl].sp.exponent = (int8_t)SDL_atoi(tok);
											//SDL_Log("%s, parsed to %i\n",tok,nd->nuclData[nd->numNucl].sp.exponent);
											nd->nuclData[nd->numNucl].sp.val = nd->nuclData[nd->numNucl].sp.val / powf(10.0f,(float)(nd->nuclData[nd->numNucl].sp.exponent));
											nd->nuclData[nd->numNucl].sp.format |= (uint16_t)(1U << 4); //exponent flag
										}
									}
								}
							}

							//parse the alpha Q-value
							char qaBuff[9];
							SDL_memcpy(qaBuff, &line[41], 8);
							for(uint8_t i=1;i<8;i++){
								if((SDL_isspace(qaBuff[i])) && (!(SDL_isspace(qaBuff[i-1])))){
									qaBuff[i] = '\0'; //terminate string at first trailing space
								}else if(i==7){
									qaBuff[8] = '\0'; //terminate string at end
								}
							}
							char qaErrBuff[6];
							SDL_memcpy(qaErrBuff, &line[49], 5);
							qaErrBuff[5] = '\0';
							trimLeadingWhiteSpace(qaErrBuff);
							
							nd->nuclData[nd->numNucl].qalpha.val = (float)SDL_atof(qaBuff);
							if(SDL_strncmp(qaErrBuff,"SY",2)==0){
								nd->nuclData[nd->numNucl].qalpha.err = 255; //systematic
							}else if(SDL_strncmp(qaErrBuff,"CA",2)==0){
								nd->nuclData[nd->numNucl].qalpha.err = 254; //calculated
							}else if(SDL_strncmp(qaErrBuff,"AP",2)==0){
								nd->nuclData[nd->numNucl].qalpha.err = 253; //approximate
							}else if(SDL_strcmp(qaErrBuff,"")!=0){
								nd->nuclData[nd->numNucl].qalpha.err = (uint8_t)SDL_atoi(qaErrBuff);
								if(nd->nuclData[nd->numNucl].qalpha.err == 0){
									SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION,"unexpected Q(alpha) string: %s\n",qaErrBuff);
									SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION,"in line: %s\n",line);
								}
							}
							nd->nuclData[nd->numNucl].qalpha.unit = VALUE_UNIT_KEV;

							//correct improperly formatted values in ENSDF
							if(((nd->nuclData[nd->numNucl].N == 53)&&(nd->nuclData[nd->numNucl].Z == 45))
							 || ((nd->nuclData[nd->numNucl].N == 32)&&(nd->nuclData[nd->numNucl].Z == 18))
							 || ((nd->nuclData[nd->numNucl].N == 67)&&(nd->nuclData[nd->numNucl].Z == 41))
							 || ((nd->nuclData[nd->numNucl].N == 66)&&(nd->nuclData[nd->numNucl].Z == 37))){
								if(nd->nuclData[nd->numNucl].qalpha.val > 0.0f){
									//wrong sign in ENSDF (eg. 50Ar, 98Rh, 103Rb, 108Nb)
									nd->nuclData[nd->numNucl].qalpha.val *= -1.0f;
								}
							}
							if(nd->nuclData[nd->numNucl].qalpha.val < -50000.0f){
								nd->nuclData[nd->numNucl].qalpha.val /= 10.0f;
							}
							if(((nd->nuclData[nd->numNucl].N == 7)&&(nd->nuclData[nd->numNucl].Z == 11)) || ((nd->nuclData[nd->numNucl].N == 105)&&(nd->nuclData[nd->numNucl].Z == 81))){
								if(SDL_fabsf(nd->nuclData[nd->numNucl].qalpha.val) < 3000.0f){
									//18Na, 186Tl values are improperly formatted (as of June 2025 ENSDF)		
									nd->nuclData[nd->numNucl].qalpha.val *= 1000.0f;
								}
							}
							if((nd->nuclData[nd->numNucl].N == 98)&&(nd->nuclData[nd->numNucl].Z == 79)){
								if(nd->nuclData[nd->numNucl].qalpha.val > 50000.0f){
									//177Au value is improperly formatted (as of June 2025 ENSDF)		
									nd->nuclData[nd->numNucl].qalpha.val -= 50000.0f;
								}
							}

							//handle expoenents
							tok = SDL_strtok_r(qaBuff,".",&saveptr);
							if(tok!=NULL){
								//SDL_Log("%s\n",tok);
								tok = SDL_strtok_r(NULL,"E+",&saveptr);
								if(tok!=NULL){
									//SDL_Log("%s\n",tok);
									nd->nuclData[nd->numNucl].qalpha.format = (uint16_t)SDL_strlen(tok);
									if(nd->nuclData[nd->numNucl].qalpha.format > 15U){
										nd->nuclData[nd->numNucl].qalpha.format = 15U; //only 4 bits available for precision
									}
									tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string (the part after the exponent, if it exists)
									if(tok!=NULL){
										//value was in exponent format
										nd->nuclData[nd->numNucl].qalpha.exponent = (int8_t)SDL_atoi(tok);
										//SDL_Log("%s, parsed to %i\n",tok,nd->nuclData[nd->numNucl].qalpha.exponent);
										nd->nuclData[nd->numNucl].qalpha.val = nd->nuclData[nd->numNucl].qalpha.val / powf(10.0f,(float)(nd->nuclData[nd->numNucl].qalpha.exponent));
										nd->nuclData[nd->numNucl].qalpha.format |= (uint16_t)(1U << 4); //exponent flag
									}
								}else{
									tok = SDL_strtok_r(qaBuff,"E",&saveptr);
									if(tok!=NULL){
										tok = SDL_strtok_r(NULL,"",&saveptr); //get the rest of the string (the part after the exponent, if it exists)
										if(tok!=NULL){
											//value was in exponent format
											nd->nuclData[nd->numNucl].qalpha.exponent = (int8_t)SDL_atoi(tok);
											//SDL_Log("%s, parsed to %i\n",tok,nd->nuclData[nd->numNucl].qalpha.exponent);
											nd->nuclData[nd->numNucl].qalpha.val = nd->nuclData[nd->numNucl].qalpha.val / powf(10.0f,(float)(nd->nuclData[nd->numNucl].qalpha.exponent));
											nd->nuclData[nd->numNucl].qalpha.format |= (uint16_t)(1U << 4); //exponent flag
										}
									}
								}
							}

						}
						firstQLine = 0;
					}else if(SDL_strcmp(typebuff+2,"Q")==0){
						//try reading separation energies and Q-values that weren't specified in the main record
						//these could be from second lines ('2 Q') or comment lines (' cQ')
						char cBuff[80],tval[80];
						SDL_strlcpy(cBuff,line,80);
						tok=SDL_strtok_r(cBuff," $={},",&saveptr);
						while(tok != NULL){
							SDL_strlcpy(tval,tok,80);
							if((SDL_strcmp(tval,"S(n)")==0)||(SDL_strcmp(tval,"SN")==0)){
								if(nd->nuclData[nd->numNucl].sn.val == 0.0f){
									tok = SDL_strtok_r(NULL," $={},",&saveptr);
									if(tok!=NULL){
										SDL_strlcpy(tval,tok,80);
										//SDL_Log("tval: %s\n",tval);
										nd->nuclData[nd->numNucl].sn.val = (float)SDL_atof(tval);
										char *saveptr2 = NULL;
										char *tok2 = SDL_strtok_r(tval,".",&saveptr2);
										if(tok2!=NULL){
											tok2 = SDL_strtok_r(NULL," ",&saveptr2);
											if(tok2!=NULL){
												//SDL_Log("tok2: %s\n",tok2);
												nd->nuclData[nd->numNucl].sn.format = (uint16_t)SDL_strlen(tok2);
											}
										}
										tok = SDL_strtok_r(NULL," $={},",&saveptr);
										if(tok!=NULL){
											SDL_strlcpy(tval,tok,80);
											//SDL_Log("tok: %s\n",tok);
											if((tval[0]=='I')&&(SDL_strlen(tval) > 1)){
												nd->nuclData[nd->numNucl].sn.err = (uint8_t)SDL_atoi(&tval[1]);
											}else if(SDL_isdigit(tval[0])){
												nd->nuclData[nd->numNucl].sn.err = (uint8_t)SDL_atoi(tval);
											}
										}
									}
								}
							}else if((SDL_strcmp(tval,"S(p)")==0)||(SDL_strcmp(tval,"SP")==0)){
								if(nd->nuclData[nd->numNucl].sp.val == 0.0f){
									tok = SDL_strtok_r(NULL," $={},",&saveptr);
									if(tok!=NULL){
										SDL_strlcpy(tval,tok,80);
										//SDL_Log("tval: %s\n",tval);
										nd->nuclData[nd->numNucl].sp.val = (float)SDL_atof(tval);
										char *saveptr2 = NULL;
										char *tok2 = SDL_strtok_r(tval,".",&saveptr2);
										if(tok2!=NULL){
											tok2 = SDL_strtok_r(NULL," ",&saveptr2);
											if(tok2!=NULL){
												//SDL_Log("tok2: %s\n",tok2);
												nd->nuclData[nd->numNucl].sp.format = (uint16_t)SDL_strlen(tok2);
											}
										}
										tok = SDL_strtok_r(NULL," $={},",&saveptr);
										if(tok!=NULL){
											SDL_strlcpy(tval,tok,80);
											//SDL_Log("tok: %s\n",tok);
											if((tval[0]=='I')&&(SDL_strlen(tval) > 1)){
												nd->nuclData[nd->numNucl].sp.err = (uint8_t)SDL_atoi(&tval[1]);
											}else if(SDL_isdigit(tval[0])){
												nd->nuclData[nd->numNucl].sp.err = (uint8_t)SDL_atoi(tval);
											}
										}
									}
								}
							}else if(SDL_strcmp(tval,"QBM")==0){
								if(nd->nuclData[nd->numNucl].qbeta.val == 0.0f){
									tok = SDL_strtok_r(NULL," $={},",&saveptr);
									if(tok!=NULL){
										SDL_strlcpy(tval,tok,80);
										//SDL_Log("tval: %s\n",tval);
										nd->nuclData[nd->numNucl].qbeta.val = (float)SDL_atof(tval);
										char *saveptr2 = NULL;
										char *tok2 = SDL_strtok_r(tval,".",&saveptr2);
										if(tok2!=NULL){
											tok2 = SDL_strtok_r(NULL," ",&saveptr2);
											if(tok2!=NULL){
												//SDL_Log("tok2: %s\n",tok2);
												nd->nuclData[nd->numNucl].qbeta.format = (uint16_t)SDL_strlen(tok2);
											}
										}
										tok = SDL_strtok_r(NULL," $={},",&saveptr);
										if(tok!=NULL){
											SDL_strlcpy(tval,tok,80);
											//SDL_Log("tok: %s\n",tok);
											if((tval[0]=='I')&&(SDL_strlen(tval) > 1)){
												nd->nuclData[nd->numNucl].qbeta.err = (uint8_t)SDL_atoi(&tval[1]);
											}else if(SDL_isdigit(tval[0])){
												nd->nuclData[nd->numNucl].qbeta.err = (uint8_t)SDL_atoi(tval);
											}
										}
									}
								}
							}else if((SDL_strcmp(tval,"Q(|a)")==0)||(SDL_strcmp(tval,"QA")==0)){
								if(nd->nuclData[nd->numNucl].qalpha.val == 0.0f){
									tok = SDL_strtok_r(NULL," $={},",&saveptr);
									if(tok!=NULL){
										SDL_strlcpy(tval,tok,80);
										//SDL_Log("tval: %s\n",tval);
										nd->nuclData[nd->numNucl].qalpha.val = (float)SDL_atof(tval);
										char *saveptr2 = NULL;
										char *tok2 = SDL_strtok_r(tval,".",&saveptr2);
										if(tok2!=NULL){
											tok2 = SDL_strtok_r(NULL," ",&saveptr2);
											if(tok2!=NULL){
												//SDL_Log("tok2: %s\n",tok2);
												nd->nuclData[nd->numNucl].qalpha.format = (uint16_t)SDL_strlen(tok2);
											}
										}
										tok = SDL_strtok_r(NULL," $={},",&saveptr);
										if(tok!=NULL){
											SDL_strlcpy(tval,tok,80);
											//SDL_Log("tok: %s\n",tok);
											if((tval[0]=='I')&&(SDL_strlen(tval) > 1)){
												nd->nuclData[nd->numNucl].qalpha.err = (uint8_t)SDL_atoi(&tval[1]);
											}else if(SDL_isdigit(tval[0])){
												nd->nuclData[nd->numNucl].qalpha.err = (uint8_t)SDL_atoi(tval);
											}
										}
									}
								}
							}
							if(tok!=NULL){
								tok = SDL_strtok_r(NULL," $={},",&saveptr);
							}
						}
					}
				}
			}

		}
	}
	//handle any business arising from the last nuclide
	if(qValDecModeFlag){
		if(nd->levels[nd->nuclData[nd->numNucl].firstLevel].numDecModes == 0){
			nd->levels[nd->nuclData[nd->numNucl].firstLevel].numDecModes = 1;
			nd->levels[nd->nuclData[nd->numNucl].firstLevel].firstDecMode = nd->numDecModes;
			nd->dcyMode[nd->numDecModes].type = qValDecModeType;
			nd->dcyMode[nd->numDecModes].prob.val = 100.0f;
			nd->dcyMode[nd->numDecModes].prob.err = 0;
			nd->dcyMode[nd->numDecModes].prob.format = 0;
		}
	}
	fclose(efile);
	
	if(nd->numNucl>=MAXNUMNUCL){
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"Attempted to import data for too many nuclei.  Increase the value of MAXNUMNUCL in levelup.h\n");
		return -1;
	}
	
  return 0;
}

//function to parse isotopic abundance data file
//assumes ENSDF data has already been parsed
int parseAbundanceData(const char * filePath, ndata * nd){

  FILE *afile;
  char *tok;
	char *saveptr = NULL;
  char str[256];//string to be read from file (will be tokenized)
  char line[256],val[MAXNUMPARSERVALS][256],tmpVal[256];
  int tokPos;//position when tokenizing
  
  int16_t Z = 0;
	int16_t A = 0;
	int16_t N = 0;
  
  //open the file and read all parameters
  if((afile=fopen(filePath,"r"))==NULL){
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"Cannot open the abundance data file %s\n",filePath);
		return -1;
	}
  while(!(feof(afile))){ //go until the end of file is reached

		if(fgets(str,256,afile)!=NULL){ //get an entire line

			SDL_strlcpy(line,str,256); //store the entire line
			//SDL_Log("%s\n",line);

			//tokenize
			tok=SDL_strtok_r(str,"=",&saveptr);
			tokPos=0;
			SDL_strlcpy(val[tokPos],tok,256);
			while(tok != NULL){
				tok = SDL_strtok_r(NULL, "=",&saveptr);
				if(tok!=NULL){
					tokPos++;
					if(tokPos<MAXNUMPARSERVALS)
						SDL_strlcpy(val[tokPos],tok,256);
					else
						break;
				}
			}

			if(tokPos == 1){
				if(SDL_strcmp(val[0],"Atomic Number ")==0){
					Z = (int16_t)SDL_atoi(val[1]);
				}else if(SDL_strcmp(val[0],"Mass Number ")==0){
					A = (int16_t)SDL_atoi(val[1]);
					N = (int16_t)(A - Z);
				}else if(SDL_strcmp(val[0],"Isotopic Composition ")==0){
					uint16_t nuclInd = getNuclInd(nd,N,Z);
					if(nuclInd < nd->numNucl){
						SDL_strlcpy(tmpVal,val[1],256);
						tok=SDL_strtok_r(tmpVal,"(",&saveptr);
						if(tok!=NULL){
							nd->nuclData[nuclInd].abundance.val = (float)(atof(tok)*100.0);
							nd->nuclData[nuclInd].abundance.format = (uint16_t)(SDL_strlen(tok)-5);
							if(nd->nuclData[nuclInd].abundance.format > 15U){
								nd->nuclData[nuclInd].abundance.format = 15U; //only 4 bits available for precision
							}
							tok=SDL_strtok_r(NULL,")",&saveptr);
							if(tok!=NULL){
								nd->nuclData[nuclInd].abundance.err = (uint8_t)SDL_atoi(tok);
								nd->nuclData[nuclInd].abundance.unit = VALUE_UNIT_PERCENT;
								//SDL_Log("Abundance for N,Z = [%i %i]: %.*f %u\n",N,Z,nd->nuclData[nuclInd].abundance.format,(double)nd->nuclData[nuclInd].abundance.val,nd->nuclData[nuclInd].abundance.err);
							}else{
								//check special cases
								if(atoi(val[1])==1){
									//100% abundance case
									nd->nuclData[nuclInd].abundance.val = 100.0f;
									nd->nuclData[nuclInd].abundance.format = 0;
									nd->nuclData[nuclInd].abundance.err = 0;
									nd->nuclData[nuclInd].abundance.unit = VALUE_UNIT_PERCENT;
								}
							}
						}
					}
				}
			}

		}
	}
	fclose(afile);
	
	SDL_Log("Finished parsing abundance data file: %s\n",filePath);
  return 0;
}

//function to parse AME2020 mass data file
//assumes ENSDF data has already been parsed
int parseMassData(const char * filePath, ndata * nd){

  FILE *mfile;
  char str[256];//string to be read from file
  char line[256],tmpVal[256];
  
  int16_t Z = 0;
	int16_t N = 0;
  
  //open the file and read all parameters
  if((mfile=fopen(filePath,"r"))==NULL){
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"Cannot open the mass data file %s\n",filePath);
		return -1;
	}
  while(!(feof(mfile))){ //go until the end of file is reached

		if(fgets(str,256,mfile)!=NULL){ //get an entire line

			str[strcspn(str,"\r\n")] = 0; //strips newline characters from the string read by fgets

			SDL_strlcpy(line,str,256); //store the entire line
			//SDL_Log("%s\n",line);

			SDL_memcpy(tmpVal,&line[6],3);
			tmpVal[3] = '\0'; //terminate string
			N = (int16_t)SDL_atoi(tmpVal);
			SDL_memcpy(tmpVal,&line[11],3);
			tmpVal[3] = '\0'; //terminate string
			Z = (int16_t)SDL_atoi(tmpVal);

			uint16_t nuclInd = getNuclInd(nd,N,Z);
			if(nuclInd < nd->numNucl){

				//mass excess
				uint8_t systematic = 0;
				SDL_memcpy(tmpVal,&line[29],12);
				tmpVal[12] = '\0'; //terminate string
				for(uint8_t i=0; i<12; i++){
					if(tmpVal[i] == '#'){
						tmpVal[i] = '\0'; //re-terminate string
						systematic = 1;
					}
				}
				double rawVal = SDL_atof(tmpVal);

				SDL_memcpy(tmpVal,&line[43],12);
				tmpVal[12] = '\0'; //terminate string
				for(uint8_t i=0; i<12; i++){
					if(tmpVal[i] == '#'){
						tmpVal[i] = '\0'; //re-terminate string
						systematic = 1;
					}
				}
				uint8_t numSigFigs = 0;
				int8_t exponent = 0;
				double rawErr = SDL_atof(tmpVal);
				//SDL_Log("rawErr: %f\n",rawErr);
				if(rawErr > 0.0){
					if(rawErr < 20.0){
						while(rawErr < 2.0){
							rawErr *= 10.0;
							numSigFigs++;
						}
					}else{
						while(rawErr >= 20.0){
							rawErr /= 10.0;
							rawVal /= 10.0;
							exponent++;
						}
					}
				}

				nd->nuclData[nuclInd].massExcess.val = rawVal;
				nd->nuclData[nuclInd].massExcess.err = (uint8_t)SDL_round(rawErr);
				nd->nuclData[nuclInd].massExcess.unit = VALUE_UNIT_KEV;
				nd->nuclData[nuclInd].massExcess.format = (uint16_t)(numSigFigs & 15U);
				if(exponent != 0){
					nd->nuclData[nuclInd].massExcess.format |= (uint16_t)(1U << 4); //exponent flag
					nd->nuclData[nuclInd].massExcess.exponent = exponent;
				}
				if(systematic){
					nd->nuclData[nuclInd].massExcess.format |= (uint16_t)(VALUETYPE_UNKNOWN << 5);
				}

				//BE/A
				systematic = 0;
				SDL_memcpy(tmpVal,&line[56],12);
				tmpVal[12] = '\0'; //terminate string
				for(uint8_t i=0; i<12; i++){
					if(tmpVal[i] == '#'){
						tmpVal[i] = '\0'; //re-terminate string
						systematic = 1;
					}
				}
				rawVal = SDL_atof(tmpVal);

				SDL_memcpy(tmpVal,&line[68],12);
				tmpVal[12] = '\0'; //terminate string
				for(uint8_t i=0; i<12; i++){
					if(tmpVal[i] == '#'){
						tmpVal[i] = '\0'; //re-terminate string
						systematic = 1;
					}
				}
				numSigFigs = 0;
				exponent = 0;
				rawErr = SDL_atof(tmpVal);
				//SDL_Log("rawErr2: %f\n",rawErr);
				if(rawErr > 0.0){
					if(rawErr < 20.0){
						while(rawErr < 2.0){
							rawErr *= 10.0;
							numSigFigs++;
						}
					}else{
						while(rawErr >= 20.0){
							rawErr /= 10.0;
							rawVal /= 10.0;
							exponent++;
						}
					}
				}

				nd->nuclData[nuclInd].beA.val = rawVal;
				nd->nuclData[nuclInd].beA.err = (uint8_t)SDL_round(rawErr);
				nd->nuclData[nuclInd].beA.unit = VALUE_UNIT_KEV;
				nd->nuclData[nuclInd].beA.format = (uint16_t)(numSigFigs & 15U);
				if(exponent != 0){
					nd->nuclData[nuclInd].beA.format |= (uint16_t)(1U << 4); //exponent flag
					nd->nuclData[nuclInd].beA.exponent = exponent;
				}
				if(systematic){
					nd->nuclData[nuclInd].beA.format |= (uint16_t)(VALUETYPE_UNKNOWN << 5);
				}

				//mass in amu
				systematic = 0;
				SDL_memcpy(tmpVal,&line[106],3);
				tmpVal[3] = '\0'; //terminate string
				rawVal = SDL_atof(tmpVal);
				SDL_memcpy(tmpVal,&line[110],13);
				tmpVal[13] = '\0'; //terminate string
				for(uint8_t i=0; i<13; i++){
					if(tmpVal[i] == '#'){
						tmpVal[i] = '\0'; //re-terminate string
						systematic = 1;
					}
				}
				rawVal += SDL_atof(tmpVal)/1000000.0;

				SDL_memcpy(tmpVal,&line[124],12);
				tmpVal[12] = '\0'; //terminate string
				for(uint8_t i=0; i<12; i++){
					if(tmpVal[i] == '#'){
						tmpVal[i] = '\0'; //re-terminate string
						systematic = 1;
					}
				}
				numSigFigs = 0;
				exponent = 0;
				rawErr = SDL_atof(tmpVal)/1000000.0;
				//SDL_Log("rawErr3: %f\n",rawErr);
				if(rawErr > 0.0){
					if(rawErr < 20.0){
						while(rawErr < 2.0){
							rawErr *= 10.0;
							numSigFigs++;
						}
					}else{
						while(rawErr >= 20.0){
							rawErr /= 10.0;
							rawVal /= 10.0;
							exponent++;
						}
					}
				}

				nd->nuclData[nuclInd].massAMU.val = rawVal;
				nd->nuclData[nuclInd].massAMU.err = (uint8_t)SDL_round(rawErr);
				nd->nuclData[nuclInd].massAMU.unit = VALUE_UNIT_AMU;
				nd->nuclData[nuclInd].massAMU.format = (uint16_t)(numSigFigs & 15U);
				if(exponent != 0){
					nd->nuclData[nuclInd].massAMU.format |= (uint16_t)(1U << 4); //exponent flag
					nd->nuclData[nuclInd].massAMU.exponent = exponent;
				}
				if(systematic){
					nd->nuclData[nuclInd].massAMU.format |= (uint16_t)(VALUETYPE_UNKNOWN << 5);
				}

			}

		}
	}
	fclose(mfile);

	//use mass excesses to re-examine Q-values and separation energies
	//and replace them if there is significant disagreement with the ENSDF values
	SDL_Log("Evaluating separation energies and Q-values using AME2020 data...\n");
	uint16_t nnuclInd = getNuclInd(nd,1,0);
	uint16_t pnuclInd = getNuclInd(nd,0,1);
	uint16_t anuclInd = getNuclInd(nd,2,2);
	if((nnuclInd < nd->numNucl)&&(pnuclInd < nd->numNucl)&&(anuclInd < nd->numNucl)){
		for(uint16_t i=0; i<nd->numNucl; i++){
			if(nd->nuclData[i].massExcess.val != 0.0){
				
				uint8_t systematic1 = 0;
				if(((nd->nuclData[i].massExcess.format >> 5U) & 15U) == VALUETYPE_UNKNOWN){
					//input mass is systematic
					systematic1 = 1;
				}

				if(systematic1 == 0){ //exclude systematic values
					//S(n)
					uint16_t nuclInd2 = getNuclInd(nd,nd->nuclData[i].N - 1,nd->nuclData[i].Z);
					if(nuclInd2 < nd->numNucl){
						if(nd->nuclData[nuclInd2].massExcess.val != 0.0){
							if(((nd->nuclData[nuclInd2].massExcess.format >> 5U) & 15U) == 0){ //exclude systematic values
								double snCalcVal = getRawDblValFromDB(&nd->nuclData[nuclInd2].massExcess) + getRawDblValFromDB(&nd->nuclData[nnuclInd].massExcess) - getRawDblValFromDB(&nd->nuclData[i].massExcess);
								if(SDL_fabs(snCalcVal - getRawValFromDB(&nd->nuclData[i].sn)) > SDL_fabs(0.3*getRawValFromDB(&nd->nuclData[i].sn))){
									//replace value
									//SDL_Log("  Replacing S(n) for nuclide with  N = %3u, Z = %3u.\n",nd->nuclData[i].N,nd->nuclData[i].Z);
									double snCalcErr = SDL_sqrt(SDL_pow(getRawDblErrFromDB(&nd->nuclData[nuclInd2].massExcess),2.0) + SDL_pow(getRawDblErrFromDB(&nd->nuclData[nnuclInd].massExcess),2.0) + SDL_pow(getRawDblErrFromDB(&nd->nuclData[i].massExcess),2.0));
									uint8_t numSigFigs = 0;
									int8_t exponent = 0;
									if(snCalcErr > 0.0){
										if(snCalcErr < 100.0){
											while(snCalcErr < 10.0){
												snCalcErr *= 10.0;
												numSigFigs++;
											}
										}else{
											while(snCalcErr >= 100.0){
												snCalcErr /= 10.0;
												snCalcVal /= 10.0;
												exponent++;
											}
										}
									}
									nd->nuclData[i].sn.val = (float)snCalcVal;
									nd->nuclData[i].sn.err = (uint8_t)SDL_round(snCalcErr);
									nd->nuclData[i].sn.unit = VALUE_UNIT_KEV;
									nd->nuclData[i].sn.format = (uint16_t)(numSigFigs & 15U);
									if(exponent != 0){
										nd->nuclData[i].sn.format |= (uint16_t)(1U << 4); //exponent flag
										nd->nuclData[i].sn.exponent = exponent;
									}
								}
							}
						}
					}
					//S(p)
					nuclInd2 = getNuclInd(nd,nd->nuclData[i].N,nd->nuclData[i].Z - 1);
					if(nuclInd2 < nd->numNucl){
						if(nd->nuclData[nuclInd2].massExcess.val != 0.0){
							if(((nd->nuclData[nuclInd2].massExcess.format >> 5U) & 15U) == 0){ //exclude systematic values
								double spCalcVal = getRawDblValFromDB(&nd->nuclData[nuclInd2].massExcess) + getRawDblValFromDB(&nd->nuclData[pnuclInd].massExcess) - getRawDblValFromDB(&nd->nuclData[i].massExcess);
								if(SDL_fabs(spCalcVal - getRawValFromDB(&nd->nuclData[i].sp)) > SDL_fabs(0.3*getRawValFromDB(&nd->nuclData[i].sp))){
									//replace value
									//SDL_Log("  Replacing S(p) for nuclide with  N = %3u, Z = %3u.\n",nd->nuclData[i].N,nd->nuclData[i].Z);
									double spCalcErr = SDL_sqrt(SDL_pow(getRawDblErrFromDB(&nd->nuclData[nuclInd2].massExcess),2.0) + SDL_pow(getRawDblErrFromDB(&nd->nuclData[pnuclInd].massExcess),2.0) + SDL_pow(getRawDblErrFromDB(&nd->nuclData[i].massExcess),2.0));
									uint8_t numSigFigs = 0;
									int8_t exponent = 0;
									if(spCalcErr > 0.0){
										if(spCalcErr < 100.0){
											while(spCalcErr < 10.0){
												spCalcErr *= 10.0;
												numSigFigs++;
											}
										}else{
											while(spCalcErr >= 100.0){
												spCalcErr /= 10.0;
												spCalcVal /= 10.0;
												exponent++;
											}
										}
									}
									nd->nuclData[i].sp.val = (float)spCalcVal;
									nd->nuclData[i].sp.err = (uint8_t)SDL_round(spCalcErr);
									nd->nuclData[i].sp.unit = VALUE_UNIT_KEV;
									nd->nuclData[i].sp.format = (uint16_t)(numSigFigs & 15U);
									if(exponent != 0){
										nd->nuclData[i].sp.format |= (uint16_t)(1U << 4); //exponent flag
										nd->nuclData[i].sp.exponent = exponent;
									}
								}
							}
						}
					}
					//Q(α)
					nuclInd2 = getNuclInd(nd,nd->nuclData[i].N - 2,nd->nuclData[i].Z - 2);
					if(nuclInd2 < nd->numNucl){
						if(nd->nuclData[nuclInd2].massExcess.val != 0.0){
							if(((nd->nuclData[nuclInd2].massExcess.format >> 5U) & 15U) == 0){ //exclude systematic values
								double qaCalcVal = getRawDblValFromDB(&nd->nuclData[i].massExcess) - getRawDblValFromDB(&nd->nuclData[nuclInd2].massExcess) - getRawDblValFromDB(&nd->nuclData[anuclInd].massExcess);
								if(SDL_fabs(qaCalcVal - getRawValFromDB(&nd->nuclData[i].qalpha)) > SDL_fabs(0.3*getRawValFromDB(&nd->nuclData[i].qalpha))){
									//replace value
									//SDL_Log("  Replacing Q(α) for nuclide with  N = %3u, Z = %3u.\n",nd->nuclData[i].N,nd->nuclData[i].Z);
									double qaCalcErr = SDL_sqrt(SDL_pow(getRawDblErrFromDB(&nd->nuclData[nuclInd2].massExcess),2.0) + SDL_pow(getRawDblErrFromDB(&nd->nuclData[anuclInd].massExcess),2.0) + SDL_pow(getRawDblErrFromDB(&nd->nuclData[i].massExcess),2.0));
									uint8_t numSigFigs = 0;
									int8_t exponent = 0;
									if(qaCalcErr > 0.0){
										if(qaCalcErr < 100.0){
											while(qaCalcErr < 10.0){
												qaCalcErr *= 10.0;
												numSigFigs++;
											}
										}else{
											while(qaCalcErr >= 100.0){
												qaCalcErr /= 10.0;
												qaCalcVal /= 10.0;
												exponent++;
											}
										}
									}
									nd->nuclData[i].qalpha.val = (float)qaCalcVal;
									nd->nuclData[i].qalpha.err = (uint8_t)SDL_round(qaCalcErr);
									nd->nuclData[i].qalpha.unit = VALUE_UNIT_KEV;
									nd->nuclData[i].qalpha.format = (uint16_t)(numSigFigs & 15U);
									if(exponent != 0){
										nd->nuclData[i].qalpha.format |= (uint16_t)(1U << 4); //exponent flag
										nd->nuclData[i].qalpha.exponent = exponent;
									}
								}
							}
						}
					}
					//Q(β-)
					nuclInd2 = getNuclInd(nd,nd->nuclData[i].N - 1,nd->nuclData[i].Z + 1);
					if(nuclInd2 < nd->numNucl){
						if(nd->nuclData[nuclInd2].massExcess.val != 0.0){
							if(((nd->nuclData[nuclInd2].massExcess.format >> 5U) & 15U) == 0){ //exclude systematic values
								double qbCalcVal = getRawDblValFromDB(&nd->nuclData[i].massExcess) - getRawDblValFromDB(&nd->nuclData[nuclInd2].massExcess);
								if(SDL_fabs(qbCalcVal - getRawValFromDB(&nd->nuclData[i].qbeta)) > SDL_fabs(0.3*getRawValFromDB(&nd->nuclData[i].qbeta))){
									//replace value
									//SDL_Log("  Replacing Q(β-) for nuclide with N = %3u, Z = %3u.\n",nd->nuclData[i].N,nd->nuclData[i].Z);
									//SDL_Log("    Old value: %f, new value: %f\n",getRawValFromDB(&nd->nuclData[i].qbeta),qbCalcVal);
									double qbCalcErr = SDL_sqrt(SDL_pow(getRawDblErrFromDB(&nd->nuclData[nuclInd2].massExcess),2.0) + SDL_pow(getRawDblErrFromDB(&nd->nuclData[i].massExcess),2.0));
									uint8_t numSigFigs = 0;
									int8_t exponent = 0;
									if(qbCalcErr > 0.0){
										if(qbCalcErr < 100.0){
											while(qbCalcErr < 10.0){
												qbCalcErr *= 10.0;
												numSigFigs++;
											}
										}else{
											while(qbCalcErr >= 100.0){
												qbCalcErr /= 10.0;
												qbCalcVal /= 10.0;
												exponent++;
											}
										}
									}
									nd->nuclData[i].qbeta.val = (float)qbCalcVal;
									nd->nuclData[i].qbeta.err = (uint8_t)SDL_round(qbCalcErr);
									nd->nuclData[i].qbeta.unit = VALUE_UNIT_KEV;
									nd->nuclData[i].qbeta.format = (uint16_t)(numSigFigs & 15U);
									if(exponent != 0){
										nd->nuclData[i].qbeta.format |= (uint16_t)(1U << 4); //exponent flag
										nd->nuclData[i].qbeta.exponent = exponent;
									}
								}
							}
						}
					}
				}

				//Q(EC)
				//(not replacing any existing values since this quantity is not tabulated in ENSDF)
				uint16_t nuclInd2 = getNuclInd(nd,nd->nuclData[i].N + 1,nd->nuclData[i].Z - 1);
				if(nuclInd2 < nd->numNucl){
					if(nd->nuclData[nuclInd2].massExcess.val != 0.0){
						uint8_t systematic2 = 0;
						if(((nd->nuclData[nuclInd2].massExcess.format >> 5U) & 15U) == VALUETYPE_UNKNOWN){
							//input mass is systematic
							systematic2 = 1;
						}
						double qecCalcVal = getRawDblValFromDB(&nd->nuclData[i].massExcess) - getRawDblValFromDB(&nd->nuclData[nuclInd2].massExcess);
						double qecCalcErr = SDL_sqrt(SDL_pow(getRawDblErrFromDB(&nd->nuclData[nuclInd2].massExcess),2.0) + SDL_pow(getRawDblErrFromDB(&nd->nuclData[i].massExcess),2.0));
						double qbpCalcVal = qecCalcVal - 1021.9979; //Q(β-) is simply Q(EC) offset by 2x the rest mass of the electron
						uint8_t numSigFigs = 0;
						int8_t exponent = 0;
						if(qecCalcErr > 0.0){
							if(qecCalcErr < 100.0){
								while(qecCalcErr < 10.0){
									qecCalcErr *= 10.0;
									numSigFigs++;
								}
							}else{
								while(qecCalcErr >= 100.0){
									qecCalcErr /= 10.0;
									qecCalcVal /= 10.0;
									qbpCalcVal /= 10.0;
									exponent++;
								}
							}
						}
						nd->nuclData[i].qec.val = (float)qecCalcVal;
						nd->nuclData[i].qec.err = (uint8_t)SDL_round(qecCalcErr);
						nd->nuclData[i].qec.unit = VALUE_UNIT_KEV;
						nd->nuclData[i].qec.format = (uint16_t)(numSigFigs & 15U);
						if(exponent != 0){
							nd->nuclData[i].qec.format |= (uint16_t)(1U << 4); //exponent flag
							nd->nuclData[i].qec.exponent = exponent;
						}
						if(systematic1 || systematic2){
							//input is systematic, so is output
							nd->nuclData[i].qec.err = 255;
						}
						nd->nuclData[i].qbetaplus.val = (float)(qbpCalcVal);
						nd->nuclData[i].qbetaplus.err = nd->nuclData[i].qec.err;
						nd->nuclData[i].qbetaplus.unit = VALUE_UNIT_KEV;
						nd->nuclData[i].qbetaplus.format = nd->nuclData[i].qec.format;
						nd->nuclData[i].qbetaplus.exponent = nd->nuclData[i].qec.exponent;
					}
				}

			}
		}
	}
	
	
	SDL_Log("Finished parsing mass data file: %s\n",filePath);
  return 0;
}

//returns 0 if the specified transition multipole between 2 states
//with the specified spin difference/sum and parity change is incorrect
uint8_t isTranMulipolarityCorrect(const uint8_t multipole, const uint8_t spinDiff, const uint8_t spinSum, const uint8_t parChange){
	
	const uint8_t mEM = (uint8_t)(multipole & 1U);
	const uint8_t mOrder = (uint8_t)((multipole >> 1U) & 15U);
	const uint8_t mDQ = (uint8_t)((multipole >> 7U) & 1U);
	
	if((mDQ)&&(mEM == 0)&&(mOrder == 2)&&((spinDiff > 2)||(spinSum < 2))){
		return 0;
	}else if((mDQ)&&(mEM == 1)&&(mOrder == 1)&&((spinDiff > 1)||(spinSum < 1))){
		return 0;
	}else if(!mDQ){
		if((mOrder < spinDiff)||(mOrder > spinSum)){
			return 0;
		}else if(((mEM == 0)&&((mOrder % 2)==0)) || ((mEM == 1)&&((mOrder % 2)==1))){
			//electric multipole, even L
			//or magnetic multipole, odd L
			if(parChange == 1){
				return 0;
			}
		}else if(((mEM == 1)&&((mOrder % 2)==0)) || ((mEM == 0)&&((mOrder % 2)==1))){
			//magnetic multipole, even L
			//or electric multipole, odd L
			if(parChange == 0){
				return 0;
			}
		}
	}

	return 1;
}

int buildDatabase(const char *appBasePath, ndata *nd){

	char filePath[256],str[8];
	
	initialize_database(nd);
	
	//parse ENSDF data files
	for(uint16_t i=1;i<((uint16_t)(MAX_NEUTRON_NUM+MAX_PROTON_NUM));i++){
		SDL_strlcpy(filePath,"",256);
		SDL_strlcat(filePath,appBasePath,256);
    SDL_strlcat(filePath,"data/ensdf/",256);
		if(i<10)
			SDL_strlcat(filePath,"ensdf.00",256);
		else if(i<100)
			SDL_strlcat(filePath,"ensdf.0",256);
		else
			SDL_strlcat(filePath,"ensdf.",256);
		sprintf(str,"%u",i);
		SDL_strlcat(filePath,str,256);
		if(parseENSDFFile(filePath,nd) == -1){ //grab data from the ENSDF file
      return -1;
    }
	}
	SDL_Log("Data imported for %i nuclei, containing:\n  %u levels (max %u)\n  %u transitions (max %u)\n  %u spin-parity values (max %u)\n  %u decay branches (max %u)\n  %u reactions (max %u)\n",nd->numNucl,nd->numLvls,MAXNUMLVLS,nd->numTran,MAXNUMTRAN,nd->numSpinParVals,MAXSPINPARVAL,nd->numDecModes,MAXNUMDECAYMODES,nd->numRxns,MAXNUMREACTIONS);
	
	//parse abundance data file
	SDL_strlcpy(filePath,"",256);
	SDL_strlcat(filePath,appBasePath,256);
	SDL_strlcat(filePath,"data/abundances.txt",256);
	if(parseAbundanceData(filePath,nd) == -1){
		return -1;
	}
	SDL_strlcpy(filePath,"",256);
	SDL_strlcat(filePath,appBasePath,256);
	SDL_strlcat(filePath,"data/masses.txt",256);
	if(parseMassData(filePath,nd) == -1){
		return -1;
	}

  //post-process the data
  for(uint16_t i=0;i<nd->numNucl;i++){
		//find ground state level
		uint8_t firstLvlWithHl = 255;
		uint8_t zeroEnLvl = 255;
		nd->nuclData[i].gsLevel = 0;
		for(uint16_t j=0; j<nd->nuclData[i].numLevels; j++){
			uint8_t eValueType = (uint8_t)((nd->levels[nd->nuclData[i].firstLevel + (uint32_t)j].energy.format >> 5U) & 15U);
			uint8_t isVariableE = ((eValueType == VALUETYPE_X)||(eValueType == VALUETYPE_PLUSX));
			if(!isVariableE){
				if(nd->levels[nd->nuclData[i].firstLevel + (uint32_t)j].energy.val == 0.0f){
					if(j<255){
						zeroEnLvl = (uint8_t)j;
					}
					break;
				}
			}
		}
    for(uint16_t j=0; j<nd->nuclData[i].numLevels; j++){
      double hl = getNuclLevelHalfLifeSeconds(nd,i,j);
			uint8_t eValueType = (uint8_t)((nd->levels[nd->nuclData[i].firstLevel + (uint32_t)j].energy.format >> 5U) & 15U);
			uint8_t isVariableE = ((eValueType == VALUETYPE_X)||(eValueType == VALUETYPE_PLUSX));
      if(hl >= -1.0){
				if((firstLvlWithHl==255)&&(j<255)){
					firstLvlWithHl=(uint8_t)j;
				}
				if((!isVariableE) || (zeroEnLvl==255)){
					//if(j!=0) SDL_Log("GS ind for nucleus %u: %u\n",i,j);
					if(j>=255){
						SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION,"GS level index for nuclide %u is too high (%u).\n",i,j);
						nd->nuclData[i].gsLevel = 0;
					}else{
						nd->nuclData[i].gsLevel = (uint8_t)j;
					}
					break;
				}
      }else if(nd->levels[nd->nuclData[i].firstLevel + (uint32_t)j].energy.val == 0.0f){
				//ground state is the level with 0 energy (or 0+X energy, if no level has 0 energy)
				if((!isVariableE) || (zeroEnLvl==255)){
					//if(j!=0) SDL_Log("GS ind for nucleus %u: %u\n",i,j);
					if(j>=255){
						SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION,"GS level index for nuclide %u is too high (%u).\n",i,j);
						nd->nuclData[i].gsLevel = 0;
					}else{
						nd->nuclData[i].gsLevel = (uint8_t)j;
					}
					break;
				}
			}
    }
		if((nd->nuclData[i].gsLevel == 0)&&(firstLvlWithHl != 255)){
			//could have searched through all the levels but didn't find a ground state
			//maybe it had variable energy or was excluded for some other reason
			nd->nuclData[i].gsLevel = firstLvlWithHl;
		}

		//check transition multipolarities for obvious errors
		for(uint16_t j=0; j<nd->nuclData[i].numLevels; j++){
			const uint32_t lInd = nd->nuclData[i].firstLevel + (uint32_t)j;
			if(nd->levels[lInd].numSpinParVals == 1){
				for(uint16_t k=0;k<nd->levels[lInd].numTran; k++){
					const uint32_t tInd = nd->levels[lInd].firstTran + (uint32_t)k;
					if(nd->tran[tInd].finalLvlOffset > 0){
						const uint32_t finalLvlInd = (uint32_t)(lInd - nd->tran[tInd].finalLvlOffset);
						if(nd->levels[finalLvlInd].numSpinParVals == 1){
							if((nd->spv[nd->levels[finalLvlInd].firstSpinParVal].spinVal == 255)||(nd->spv[nd->levels[lInd].firstSpinParVal].spinVal == 255)){
								//at least one of the spins is unknown
								continue;
							}else if((nd->spv[nd->levels[finalLvlInd].firstSpinParVal].parVal == 0)||(nd->spv[nd->levels[lInd].firstSpinParVal].parVal == 0)){
								//at least one of the parities is unknown
								continue;
							}
							const uint8_t halfInt = (uint8_t)(nd->levels[lInd].format & 1U);
							const int initSpin = (int)(nd->spv[nd->levels[lInd].firstSpinParVal].spinVal);
							const int finalSpin = (int)(nd->spv[nd->levels[finalLvlInd].firstSpinParVal].spinVal);
							const int initPar = (int)(nd->spv[nd->levels[lInd].firstSpinParVal].parVal);
							const int finalPar = (int)(nd->spv[nd->levels[finalLvlInd].firstSpinParVal].parVal);
							uint8_t spinDiff = (uint8_t)SDL_abs(initSpin - finalSpin);
							uint8_t spinSum = (uint8_t)(initSpin + finalSpin);
							if(halfInt){spinDiff = spinDiff / 2;}
							if(halfInt){spinSum = spinSum / 2;}
							uint8_t parChange = (!(finalPar == initPar));
							if(nd->tran[tInd].numMultipoles == 1){

								uint8_t correctMult = isTranMulipolarityCorrect(nd->tran[tInd].multipole[0],spinDiff,spinSum,parChange);

								if(correctMult == 0){
									//multipolarity appears to be incorrect

									const uint8_t mEM = (uint8_t)(nd->tran[tInd].multipole[0] & 1U);
									const uint8_t mOrder = (uint8_t)((nd->tran[tInd].multipole[0] >> 1U) & 15U);
									const uint8_t mDQ = (uint8_t)((nd->tran[tInd].multipole[0] >> 7U) & 1U);
									const uint8_t mTentative = (uint8_t)((nd->tran[tInd].multipole[0] >> 5U) & 3U);
									char strOut[32], strOut2[32];
									getNuclNameStr(strOut,&nd->nuclData[i],255);
									getGammaEnergyStr(strOut2,nd,tInd,1);
									if(!mDQ){
										if(halfInt){
											SDL_Log("Nuclide %s transition with energy %s keV appears to have incorrect multipolarity %s%u (initial spin-parity: %u/2%s, final spin-parity %u/2%s).\n",strOut,strOut2,(mEM == 0) ? "E" : "M",mOrder,initSpin,(initPar == 1) ? "+" : "-",finalSpin,(finalPar == 1) ? "+" : "-");
										}else{
											SDL_Log("Nuclide %s transition with energy %s keV appears to have incorrect multipolarity %s%u (initial spin-parity: %u%s, final spin-parity %u%s).\n",strOut,strOut2,(mEM == 0) ? "E" : "M",mOrder,initSpin,(initPar == 1) ? "+" : "-",finalSpin,(finalPar == 1) ? "+" : "-");
										}
									}else{
										if(halfInt){
											SDL_Log("Nuclide %s transition with energy %s keV appears to have incorrect multipolarity %s (initial spin-parity: %u/2%s, final spin-parity %u/2%s).\n",strOut,strOut2,(mOrder == 1) ? "D" : "Q",initSpin,(initPar == 1) ? "+" : "-",finalSpin,(finalPar == 1) ? "+" : "-");
										}else{
											SDL_Log("Nuclide %s transition with energy %s keV appears to have incorrect multipolarity %s (initial spin-parity: %u%s, final spin-parity %u%s).\n",strOut,strOut2,(mOrder == 1) ? "D" : "Q",initSpin,(initPar == 1) ? "+" : "-",finalSpin,(finalPar == 1) ? "+" : "-");
										}
									}

									//maybe the final level was improperly set
									//check nearby levels of similar energy
									for(int lvlSearch = -10; lvlSearch <= 10; lvlSearch++){
										if((uint32_t)((int32_t)finalLvlInd + lvlSearch) < nd->nuclData[i].firstLevel){
											continue; //can only look at levels within the same nuclide
										}else if((uint32_t)((int32_t)finalLvlInd + lvlSearch) >= (nd->nuclData[i].firstLevel + nd->nuclData[i].numLevels)){
											continue; //can only look at levels within the same nuclide
										}
										uint32_t lvlSearchInd = (uint32_t)((int32_t)finalLvlInd + lvlSearch);
										if(nd->levels[lvlSearchInd].numSpinParVals == 1){
											uint8_t eValueType1 = (uint8_t)((nd->levels[lvlSearchInd].energy.format >> 5U) & 15U);
											uint8_t eValueType2 = (uint8_t)((nd->levels[finalLvlInd].energy.format >> 5U) & 15U);
											if(eValueType1 == eValueType2){
												if(SDL_fabs(getLevelEnergykeV(nd,lvlSearchInd) - getLevelEnergykeV(nd,finalLvlInd)) < 1.0){
													//this is a possible candidate for the correct final level
													spinDiff = (uint8_t)SDL_abs(initSpin - ((int)(nd->spv[nd->levels[lvlSearchInd].firstSpinParVal].spinVal)));
													spinSum = (uint8_t)(initSpin + ((int)(nd->spv[nd->levels[lvlSearchInd].firstSpinParVal].spinVal)));
													if(halfInt){spinDiff = spinDiff / 2;}
													if(halfInt){spinSum = spinSum / 2;}
													parChange = (!(((int)nd->spv[nd->levels[lvlSearchInd].firstSpinParVal].parVal) == initPar));
													correctMult = isTranMulipolarityCorrect(nd->tran[tInd].multipole[0],spinDiff,spinSum,parChange);
													if(correctMult){
														//re-assign the final transition
														SDL_Log("  Correcting final level of transition by %i.\n",lvlSearch);
														nd->tran[tInd].finalLvlOffset = (uint16_t)((int)nd->tran[tInd].finalLvlOffset - lvlSearch);
														break;
													}
												}
											}
										}
									}

									if(correctMult == 0){
										//see if the transition energy actually corresponds to a final level energy
										for(uint32_t checkLvlInd = nd->nuclData[i].firstLevel; checkLvlInd<(nd->nuclData[i].firstLevel + nd->nuclData[i].numLevels); checkLvlInd++){
											uint8_t eValueType1 = (uint8_t)((nd->levels[checkLvlInd].energy.format >> 5U) & 15U);
											uint8_t eValueType2 = (uint8_t)((nd->levels[finalLvlInd].energy.format >> 5U) & 15U);
											if(eValueType1 == eValueType2){
												if(SDL_fabsf(nd->levels[checkLvlInd].energy.val - nd->tran[tInd].energy.val) < 1.0f){
													//this is a possible candidate for the correct final level
													spinDiff = (uint8_t)SDL_abs(initSpin - ((int)(nd->spv[nd->levels[checkLvlInd].firstSpinParVal].spinVal)));
													spinSum = (uint8_t)(initSpin + ((int)(nd->spv[nd->levels[checkLvlInd].firstSpinParVal].spinVal)));
													if(halfInt){spinDiff = spinDiff / 2;}
													if(halfInt){spinSum = spinSum / 2;}
													parChange = (!(((int)nd->spv[nd->levels[checkLvlInd].firstSpinParVal].parVal) == initPar));
													correctMult = isTranMulipolarityCorrect(nd->tran[tInd].multipole[0],spinDiff,spinSum,parChange);
													if(correctMult){
														//re-assign the final level
														SDL_Log("  Gamma energy appears to be final level energy instead.\n");
														nd->tran[tInd].finalLvlOffset = (uint16_t)(nd->tran[tInd].finalLvlOffset - checkLvlInd + finalLvlInd);
														SDL_Log("  Correcting final level offset to %u.\n",nd->tran[tInd].finalLvlOffset);
														//determine the energy of the transition
														nd->tran[tInd].energy.val = nd->levels[checkLvlInd+nd->tran[tInd].finalLvlOffset].energy.val - nd->levels[checkLvlInd].energy.val;
														nd->tran[tInd].energy.err = 0; //error unknown
														break;
													}
												}
											}
										}
									}

									if(correctMult == 0){
										if(mTentative == TENTATIVEMULT_DERIVED){
											//multipolarity probably incorrectly derived by the evaluator
											spinDiff = (uint8_t)SDL_abs(initSpin - finalSpin);
											spinSum = (uint8_t)(initSpin + finalSpin);
											if(halfInt){spinDiff = spinDiff / 2;}
											if(halfInt){spinSum = spinSum / 2;}
											parChange = (!(finalPar == initPar));
											//change derived multipolarity
											nd->tran[tInd].multipole[0] = 0; //reset value
											nd->tran[tInd].multipole[0] |= (uint8_t)(TENTATIVEMULT_DERIVED << 5);
											if(spinDiff > 0){
												nd->tran[tInd].multipole[0] |= (uint8_t)((uint8_t)(spinDiff) << 1);
												if(parChange){
													if((spinDiff%2) == 0){
														nd->tran[tInd].multipole[0] |= (uint8_t)(1U); //magnetic
													}else{
														nd->tran[tInd].multipole[0] &= (uint8_t)(~(uint8_t)(1U)); //electric
													}
												}else{
													if((spinDiff%2) == 0){
														nd->tran[tInd].multipole[0] &= (uint8_t)(~(uint8_t)(1U)); //electric
													}else{
														nd->tran[tInd].multipole[0] |= (uint8_t)(1U); //magnetic
													}
												}
												SDL_Log("  Modified derived spin-parity.\n");
											}else{
												if((spinSum == 0)&&(parChange == 0)){
													//E0 transition if 0+ -> 0+
													nd->tran[tInd].multipole[0] &= (uint8_t)(~(uint8_t)(1U)); //electric
													nd->tran[tInd].multipole[0] |= (uint8_t)((uint8_t)(0U) << 1);
													SDL_Log("  Modified derived spin-parity to E0.\n");
												}else if(spinSum == 0){
													//magnetic monopole? IMPOSSIBURU
													SDL_Log("  Transition appears to be M0, not possible!\n");
												}else{
													//assume E1 or M1
													nd->tran[tInd].multipole[0] |= (uint8_t)((uint8_t)(1U) << 1);
													if(parChange){
														nd->tran[tInd].multipole[0] &= (uint8_t)(~(uint8_t)(1U)); //electric
														SDL_Log("  Modified derived spin-parity to E1.\n");
													}else{
														nd->tran[tInd].multipole[0] |= (uint8_t)(1U); //magnetic
														SDL_Log("  Modified derived spin-parity to M1.\n");
													}
												}
											}
											
										}
									}


								}
							}
						}
					}
				}
			}
		}
  }

	//write the database to disk
	if(nd->numNucl<=0){
    SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"no valid ENSDF data was found.\nPlease check that ENSDF files exist in the data/ensdf directory.\n");
    return -1;
  }
	SDL_Log("Database build finished.\n");
	return 0;
}

//parse all app data
int parseAppData(app_data *restrict dat, const char *appBasePath){

	//check validity of data format
	if(VALUETYPE_ENUM_LENGTH > /* DISABLES CODE */ (16)){
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"VALUETYPE_ENUM_LENGTH is too long, can't store as 4 bits in a bit pattern (eg. level->halfLife.format).\n");
		return -1;
	}else if(MAX_SPIN_VARS > /* DISABLES CODE */ (32)){
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"MAX_SPIN_VARS is too large, can't store as 5 bits in a bit pattern (eg. spinparval->format).\n");
		return -1;
	}else if(TENTATIVESP_ENUM_LENGTH > /* DISABLES CODE */ (16)){
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"TENTATIVESP_ENUM_LENGTH is too large, can't store as 4 bits in a bit pattern (eg. spinparval->format).\n");
		return -1;
	}else if(TENTATIVEMULT_ENUM_LENGTH > /* DISABLES CODE */ (4)){
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"TENTATIVEMULT_ENUM_LENGTH is too large, can't store as 2 bits in a bit pattern (eg. transition->multipole).\n");
		return -1;
	}else if(VALUE_UNIT_ENUM_LENGTH > /* DISABLES CODE */ (128)){
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"VALUE_UNIT_ENUM_LENGTH is too large, can't store as 7 bits (eg. valWithErr->unit).\n");
		return -1;
	}else if(LCOMMENT_ENUM_LENGTH > /* DISABLES CODE */ (8)){
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"LCOMMENT_ENUM_LENGTH is too large, can't use values as indices in a 8-bit bit-pattern (eg. level->hasComment).\n");
		return -1;
	}else if(TCOMMENT_ENUM_LENGTH > /* DISABLES CODE */ (8)){
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"TCOMMENT_ENUM_LENGTH is too large, can't use values as indices in a 8-bit bit-pattern (eg. transition->hasComment).\n");
		return -1;
	}else if(MAX_RXN_STRLEN >= /* DISABLES CODE */ (255)){
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"MAX_RXN_STRLEN is too large, can't use 255 as a special return value in parseRxn().\n");
		return -1;
	}else if(MAXRXNSPERNUCL > /* DISABLES CODE */ (64)){
		SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"MAXRXNSPERNUCL is too large, can't index reactions in a 64-bit bit-pattern (level->populatingRxns).\n");
		return -1;
	}

	asset_mapping *restrict stringIDmap=(asset_mapping*)SDL_calloc(1,sizeof(asset_mapping)); //allocated on heap to not overflow the stack

	//set default values
	dat->numLocStrings=0;
	SDL_memset(dat->locStringIDs,0,sizeof(dat->locStringIDs));

	//start parsing data
	if(parseStrings(dat,stringIDmap,appBasePath)==-1) return -1;
	if(parseAppRules(dat,stringIDmap,appBasePath)==-1) return -1;
	SDL_free(stringIDmap);

	if(buildDatabase(appBasePath,&dat->ndat)==-1) return -1;

	//summarize
	SDL_Log("Data parsing complete.\n");
	SDL_Log("  Number of localization strings parsed:    %7i (%7i max)\n",dat->numLocStrings,LOCSTR_ENUM_LENGTH);
	SDL_Log("  ENSDF string buffer size:                 %7i (%7i max)\n",dat->ndat.ensdfStrBufLen,ENSDFSTRBUFSIZE);

	return 0; //success
  
}
