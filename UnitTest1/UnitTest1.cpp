#include "pch.h"
#include "CppUnitTest.h"
#include "..\Lab_08\Graph.h"
#include "..\Lab_08\Graph.cpp"
#include <fstream>
#include <cstdio>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        TEST_METHOD(TestReadGraphFromFile_Success)
        {
            const char* filename = "test_graph_1.txt";
            {
                std::ofstream outFile(filename);
                outFile << "4 4\n1 2\n1 3\n2 4\n3 4\n";
            }

            std::vector<std::vector<unsigned int>> graph;
            unsigned int verticesCount = 0, edgesCount = 0;

            bool result = readGraphFromFile(filename, graph, verticesCount, edgesCount);

            Assert::IsTrue(result);
            Assert::AreEqual(4u, verticesCount);
            Assert::AreEqual(4u, edgesCount);
            Assert::AreEqual(static_cast<unsigned long>(graph.size()), 4ul);

            Assert::AreEqual(2u, static_cast<unsigned int>(graph[0].size()));
            Assert::AreEqual(2u, static_cast<unsigned int>(graph[1].size()));
            Assert::AreEqual(2u, static_cast<unsigned int>(graph[2].size()));
            Assert::AreEqual(2u, static_cast<unsigned int>(graph[3].size()));

            std::remove(filename);
        }

        TEST_METHOD(TestReadGraphFromFile_FileNotFound)
        {
            std::vector<std::vector<unsigned int>> graph;
            unsigned int verticesCount = 0, edgesCount = 0;

            bool result = readGraphFromFile("nonexistent_file.txt", graph, verticesCount, edgesCount);
            Assert::IsFalse(result);
        }

        TEST_METHOD(TestReadGraphFromFile_InvalidFormat)
        {
            const char* filename = "test_graph_2.txt";
            {
                std::ofstream outFile(filename);
                outFile << "4 4\n1 2\n1 3\n2\n";
            }

            std::vector<std::vector<unsigned int>> graph;
            unsigned int verticesCount = 0, edgesCount = 0;

            bool result = readGraphFromFile(filename, graph, verticesCount, edgesCount);
            Assert::IsFalse(result);

            std::remove(filename);
        }
    };
}
