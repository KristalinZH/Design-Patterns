#include "Labels/Label.hpp"
#include "Labels/SimpleLabel.hpp"
#include "Decorators/LabelDecoratorBase.hpp"
#include "Decorators/TextTransformationDecorator.hpp"
#include "Factories/CensorTransformationFactory.hpp"
#include <catch2/catch_test_macros.hpp>
#include <memory>

TEST_CASE("CensorTransformationFactory caches and reuses words with length 4 or less", "[CensorTransformationFactory]") {
    CensorTransformationFactory factory;

    SECTION("Reuses exact same instance for length 4 (upper boundary)") {
        auto first = factory.create("abcd");
        auto second = factory.create("abcd");

        REQUIRE(first != nullptr);
        REQUIRE(first.get() == second.get());
        REQUIRE(factory.getCachedCount() == 1);
        REQUIRE(first->transform("abcd efgh abcd") == "**** efgh ****");
    }

    SECTION("Caches lengths 0, 1, 2, 3, and 4") {
        auto w0a = factory.create("");
        auto w0b = factory.create("");
        auto w1a = factory.create("a");
        auto w1b = factory.create("a");
        auto w2a = factory.create("ab");
        auto w2b = factory.create("ab");
        auto w3a = factory.create("abc");
        auto w3b = factory.create("abc");
        auto w4a = factory.create("abcd");
        auto w4b = factory.create("abcd");

        REQUIRE(w0a.get() == w0b.get());
        REQUIRE(w1a.get() == w1b.get());
        REQUIRE(w2a.get() == w2b.get());
        REQUIRE(w3a.get() == w3b.get());
        REQUIRE(w4a.get() == w4b.get());
        REQUIRE(factory.getCachedCount() == 5);
    }

    SECTION("Different short words and different casing get distinct cached instances") {
        auto lower = factory.create("abc");
        auto upper = factory.create("ABC");
        auto other = factory.create("xyz");

        REQUIRE(lower.get() != upper.get());
        REQUIRE(lower.get() != other.get());
        REQUIRE(upper.get() != other.get());
        REQUIRE(factory.getCachedCount() == 3);
    }

    SECTION("Factory keeps cached flyweight alive even after external references are dropped") {
        std::weak_ptr<const CensorTransformation> observer;
        {
            auto temp = factory.create("bad");
            observer = temp;
            REQUIRE_FALSE(observer.expired());
        }

        REQUIRE_FALSE(observer.expired());
        auto reused = factory.create("bad");
        REQUIRE(reused.get() == observer.lock().get());
    }
}

TEST_CASE("CensorTransformationFactory creates a new instance each time for words longer than 4 characters", "[CensorTransformationFactory]") {
    CensorTransformationFactory factory;

    SECTION("Length 5 (first non-cached boundary)") {
        auto first = factory.create("abcde");
        auto second = factory.create("abcde");

        REQUIRE(first != nullptr);
        REQUIRE(second != nullptr);
        REQUIRE(first.get() != second.get());
        REQUIRE(first->equals(*second));
        REQUIRE(factory.getCachedCount() == 0);
        REQUIRE(first->transform("abcde test") == "***** test");
    }

    SECTION("Longer words are never added to cache") {
        auto first = factory.create("forbidden");
        auto second = factory.create("forbidden");

        REQUIRE(first.get() != second.get());
        REQUIRE(first->equals(*second));
        REQUIRE(factory.getCachedCount() == 0);
    }
}

TEST_CASE("Flyweight censor transformations work seamlessly across multiple decorated labels", "[CensorTransformationFactory]") {
    CensorTransformationFactory factory;

    auto sharedCensor1 = factory.create("bad");
    auto sharedCensor2 = factory.create("bad");
    REQUIRE(sharedCensor1.get() == sharedCensor2.get());

    std::unique_ptr<Label> label1 = std::make_unique<TextTransformationDecorator>(
        std::make_unique<SimpleLabel>("bad wolf"),
        sharedCensor1
    );
    std::unique_ptr<Label> label2 = std::make_unique<TextTransformationDecorator>(
        std::make_unique<SimpleLabel>("very bad dog"),
        sharedCensor2
    );

    REQUIRE(label1->getText() == "*** wolf");
    REQUIRE(label2->getText() == "very *** dog");

    TextTransformationDecorator toRemove(
        std::make_unique<SimpleLabel>(""),
        factory.create("bad")
    );
    label1 = LabelDecoratorBase::removeDecoratorFrom(std::move(label1), toRemove);

    REQUIRE(label1->getText() == "bad wolf");
    REQUIRE(label2->getText() == "very *** dog");
}