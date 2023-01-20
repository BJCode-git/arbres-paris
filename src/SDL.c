#include "../include/SDL.h" 
//#define FAILURE (a) fprintf(stderr,a); return;
#define SDL_ERROR(widget) {afficher_erreur("Erreur SDL_Init : %s",SDL_GetError()); quitter_affichage(widget); return;}
//#define WIN_WIDTH 1400
//#define WIN_HEIGHT 1000

void MainWindowConstructor(MainWindow *widget){
	if(widget == NULL)
		return;
	widget->window = NULL;
	widget->render = NULL;
	widget->width = 600;
	widget->height = 600;
	widget->padding = 10;
	widget->available_width = widget->width - 2*widget->padding;
	widget->available_height = widget->height - 2*widget->padding;

}

static Point Point_min,Point_max;
static double scaleX = 600, scaleY = 600;

//static float scope = 1.0;

void updateExtremum(Graphe *G){
	Point_min.x = __FLT_MAX__;Point_min.y = __FLT_MAX__;
	Point_max.x = 0;Point_max.y = 0;

	for(size_t i=0;i<G->n_sommets ;i++){

		if(G->S[i].position.x < Point_min.x)
			Point_min.x = G->S[i].position.x;
		if(G->S[i].position.x > Point_max.x)
			Point_max.x = G->S[i].position.x ;

		if(G->S[i].position.y < Point_min.y)
			Point_min.y = G->S[i].position.y;
		if(G->S[i].position.y > Point_max.y)
			Point_max.y = G->S[i].position.y ;

	}
	
	scaleX = Point_max.x - Point_min.x;
	scaleY = Point_max.y - Point_min.y;
}

void renderNodes(MainWindow *widget, Graphe *G){
	SDL_SetRenderDrawColor(widget->render, 39, 174, 96, 255);

	for(size_t i=0;i<G->n_sommets ;i++){

		float x = (G->S[i].position.x  - Point_min.x)/scaleX * widget->available_width + widget->padding, 
			  y = (G->S[i].position.y  - Point_min.y)/scaleY * widget->available_height + widget->padding;
		/*
		if( x >= 1 || y>=1)
			updateExtremum(G);
		*/
		drawCircle(widget,x,y,2);
		//SDL_RenderDrawPointF(widget->render ,(float) x, (float) y );
	}
}

void renderEdges(MainWindow *widget, Graphe *G){
	SDL_SetRenderDrawColor(widget->render, 0, 255, 255, 255);//0, 255, 255

	for(size_t i=0;i<G->n_arcs ;i++){

		float xg = (G->S[G->A[i].g].position.x  - Point_min.x)/scaleX * widget->available_width  + widget->padding, 
			   yg = (G->S[G->A[i].g].position.y  - Point_min.y)/scaleY * widget->available_height + widget->padding,
			   xd = (G->S[G->A[i].d].position.x  - Point_min.x)/scaleX * widget->available_width  + widget->padding, 
			   yd = (G->S[G->A[i].d].position.y  - Point_min.y)/scaleY * widget->available_height + widget->padding;

		//SDL_RenderDrawPointF(render ,x, y );
		SDL_RenderDrawLineF(widget->render,(float) xg,(float)yg,(float)xd,(float)yd);
	}
}

void AdaptWindowToScreenAvalaibleSize(MainWindow *widget){
	SDL_DisplayMode dm;
	if (SDL_GetDesktopDisplayMode(0, &dm) != 0){
		afficher_avertissement("SDL_GetDesktopDisplayMode a échoué: %s", SDL_GetError());
		return;
	}
	widget->width = 0.9*dm.w;
	widget->height = 0.9*dm.h;
	widget->available_width = widget->width - 2*widget->padding;
	widget->available_height = widget->height - 2*widget->padding;
	
}

void affichage_graphique(MainWindow *widget,Graphe *G){

	if( 0 != SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_NOPARACHUTE) )
		SDL_ERROR(widget)
	
	 AdaptWindowToScreenAvalaibleSize(widget);

	widget->window = SDL_CreateWindow("Arbre Couvrant",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,widget->width ,widget->height,SDL_WINDOW_SHOWN);
	if(widget->window == NULL){
		SDL_ERROR(widget)
	}

	widget->render = SDL_CreateRenderer(widget->window,-1,SDL_RENDERER_ACCELERATED);
	if(widget->render == NULL){
		SDL_ERROR(widget)
	}

	
	SDL_SetRenderDrawColor(widget->render, 255, 255, 255, 255);
	//SDL_SetRenderDrawBlendMode(widget->render, SDL_BLENDMODE_BLEND);

	SDL_RenderClear(widget->render);
	
	updateExtremum(G);
	//updateExtremum(G);

	//printf("max : ( %lf ; %lf ) , min : ( %lf ; %lf )  \n",max.x,max.y,min.x,min.y);

	renderEdges(widget,G);
	renderNodes(widget,G);

	SDL_RenderPresent(widget->render);

	SDL_bool quit =	SDL_FALSE;
	SDL_Event event;

	while(!quit){

		SDL_WaitEvent(&event);
		if(event.type == SDL_QUIT)
			quit = SDL_TRUE;
		SDL_Delay(20);
	}

	quitter_affichage(widget);

}

void quitter_affichage(MainWindow *widget){
	if( widget == NULL)
		return;
		
	SDL_DestroyRenderer(widget->render);
	SDL_DestroyWindow(widget->window);
	SDL_Quit();
}


void drawCircle(MainWindow *widget, float x, float y, float rayon){
	/*
	 link: https://gist.github.com/Gumichan01/332c26f6197a432db91cc4327fcabb1c
	*/
	float offsetx, offsety, d;
   
    //CHECK_RENDERER_MAGIC(widget->render, -1);

    offsetx = 0;
    offsety = rayon;
    d = rayon -1;

    while (offsety >= offsetx) {

        SDL_RenderDrawLineF(widget->render, x - offsety, y + offsetx,
                                     x + offsety, y + offsetx);
        SDL_RenderDrawLineF(widget->render, x - offsetx, y + offsety,
                                     x + offsetx, y + offsety);
        SDL_RenderDrawLineF(widget->render, x - offsetx, y - offsety,
                                     x + offsetx, y - offsety);
        SDL_RenderDrawLineF(widget->render, x - offsety, y - offsetx,
                                     x + offsety, y - offsetx);

        if (d >= 2*offsetx) {
            d -= 2*offsetx + 1;
            offsetx +=1;
        }
        else if (d < 2 * (rayon - offsety)) {
            d += 2 * offsety - 1;
            offsety -= 1;
        }
        else {
            d += 2 * (offsety - offsetx - 1);
            offsety -= 1;
            offsetx += 1;
        }
    }

}

