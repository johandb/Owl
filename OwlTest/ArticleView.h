#define Uses_Owlindow

#include <Owl.h>
#include <OwlBtree.h>

using namespace owl;

struct ArticleRecord
{
	char id[8];
	char description[20];
	double prijs;
};


class ArticleView : public OwlWindow
{
public:
	ArticleView(int x, int y, int h, int w, std::string title = "");
	~ArticleView();

	void handleEvent(OwlEvent* event) override;

	void addArticle();

private:
	void initialize();

	OwlBTree bt;
};
