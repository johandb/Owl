#define Uses_OwlWindow

#include <Owl.h>
#include <OwlBtree.h>
#include <vector>

using namespace owl;

struct ArticleRecord
{
	char id[9];
	char description[21];
	double prijs;
};

class ArticleView : public OwlWindow
{
public:
	ArticleView(int x, int y, int h, int w, std::string title = "");
	~ArticleView();

	void paint() override;
	void handleEvent(OwlEvent* event) override;

	void addArticle();
	void modifyArticle();
	void deleteArticle();
	void searchArticle();

private:
	void initialize();
	void loadArticles();
	int getVisibleRows() const;

	OwlBTree bt;
	std::vector<ArticleRecord> articles;

	int selectedIndex = 0;
	int topIndex = 0;
};
